#include <iostream>

// GLAD se incluye antes que GLFW
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "common/resource_manager.h"
#include "graficos/shader.h"
#include "mundo/camera_system.h"
#include "mundo/scene.h"
#include "graficos/renderer.h"
#include "vuelo/input_handler.h"
#include <algorithm>                              // std::min
#include <dlfdm/fdmsolver.h>                      // el FDM
#include <dlfdm/models/aircraft/jettrainer.h>     // el avión de la cátedra y su equilibrio
#include "vuelo/flight_conversion.h"
#include "mundo/game_logic.h"
#include "mundo/hud.h"
#include <glm/gtc/matrix_transform.hpp>

// ancho y alto del framebuffer, en píxeles. Arrancan con el tamaño inicial de la ventana.
// Son globales, o sea que están afuera de main, para que el callback las pueda escribir y main las pueda leer.
int g_width = 800;
int g_height = 600;
bool g_resized = false;   // bandera. El callback la pone en true y main la vuelve a false cuando aplica el cambio.
bool g_switch_camera = false;
bool g_hud_is_on = true;
bool g_night = false;
// funcion de callback para cuando cambia el tamaño de la ventana. No la llamamos nosotros,
// la llama GLFW adentro de glfwPollEvents cada vez que cambia el tamaño.
// window no lo usamos, y [[maybe_unused]] evita que el compilador avise que sobra.
void framebuffer_size_callback([[maybe_unused]] GLFWwindow* window, int width, int height)
{
    // OpenGL pasa a dibujar en todo el rectángulo nuevo.
    glViewport(0, 0, width, height);

    // anotamos el tamaño nuevo y levantamos la bandera. La cámara está adentro de main y desde acá no se ve,
    // así que la proyección la recalcula main en el bucle.
    g_width = width;
    g_height = height;
    g_resized = true;
}

//calback para la camara. Tecla C y H y N para noche.
void key_callback([[maybe_unused]] GLFWwindow* window, int key, [[maybe_unused]] int scancode, int action, [[maybe_unused]] int mods){
    
    if (key == GLFW_KEY_C && action == GLFW_PRESS){
        g_switch_camera = true;
    }

    if (key == GLFW_KEY_H && action == GLFW_PRESS){
        if (g_hud_is_on) g_hud_is_on = false;
        else g_hud_is_on = true;
    }

    if (key == GLFW_KEY_N && action == GLFW_PRESS){
        if (g_night) g_night = false;
        else g_night = true;
    }
}

// luces de las alas. Dice si están prendidas, un segundo sí y un segundo no.
// recibe el reloj en segundos. Al pasarlo a int se pierden los decimales, y el % 2 da 0 en los segundos pares.
// entonces cada un segundo se prende y apaga.
bool wing_lights_are_on(double time){
    return (int)time % 2 == 0;
}

int main()
{

    // Se carga el modelo del avión.
    ResourceManager resources("assets");
    //cargamos el modelo del avión desde ese archivo.
    const ModelData& aircraft_model = resources.load_model("s211", "modelos/s211-v3.obj");
    if (aircraft_model.empty()) {
        return 1;
    }

    const ShaderSource& solid_source = resources.load_shader_source("solid", "shaders/solid.vs", "shaders/solid.fs");
    const ShaderSource& sky_source = resources.load_shader_source("sky", "shaders/sky.vs", "shaders/sky.fs");
    const ShaderSource& hud_source = resources.load_shader_source("hud", "shaders/hud.vs", "shaders/hud.fs");

    if (solid_source.fs.empty() || solid_source.vs.empty()){
        return 1;
    }

    // Iniciar GLFW
    if (!glfwInit()) {
        std::cerr << "No se pudo iniciar GLFW\n";
        return 1;
    }

    // Pedir OpenGL 4.6 en core profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //multisampling
    glfwWindowHint(GLFW_SAMPLES, 8);

    // Crear la ventana con su contexto de OpenGL
    GLFWwindow* window = glfwCreateWindow(800, 600, "Simulador de vuelo", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "No se pudo crear la ventana\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);

    // Cargar las funciones de OpenGL
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "No se pudieron cargar las funciones de OpenGL\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    // Sincronizar con el monitor
    glfwSwapInterval(1);

    // registramos el callback. Le pasamos la ventana y el nombre de la función, sin paréntesis,
    // porque no la llamamos ahora, solo le avisamos a GLFW cuál tiene que llamar cuando cambie el tamaño.
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //calback para la camara.
    glfwSetKeyCallback(window, key_callback);

    // estas lineas de codigo son clave. Nosotros tenemos que llamar si o si a glfwDestroyWindow y a glfwTerminate al terminar un programa, sea por el motivo que sea.
    // si la compilación falla, no puedo hacer un return 1 xq terminaria el sistema sin llamar a las funciones esas. Entonces, ahora al bucle principal le agregamos exit_code == 0   && como condicion
    // para que no entre al bucle si falló la compilación.
    // Las mallas van dentro por dos motivos. 1 por el mismo motivo que solid_shader, el segundo motivo es que tiene que crearse despues de gladLoadGL
    // porque cada funcion gl es un puntero que GLAD llena al cargarse y si glad no está cargado y llamás ponele glCreateBuffers, el puntero está vacio.
    int exit_code = 0;
    {

        Renderer renderer;
        if (!renderer.init(solid_source,sky_source,hud_source)) {
            exit_code = 1;
        }

        //para el cielo
        std::vector<ImageData> sky_faces;
        sky_faces.push_back(resources.load_image("texturas/cielo/right.png", false));
        sky_faces.push_back(resources.load_image("texturas/cielo/left.png", false));
        sky_faces.push_back(resources.load_image("texturas/cielo/top.png", false));
        sky_faces.push_back(resources.load_image("texturas/cielo/bottom.png", false));
        sky_faces.push_back(resources.load_image("texturas/cielo/front.png", false));
        sky_faces.push_back(resources.load_image("texturas/cielo/back.png", false));

        //para el pasto
        ImageData grass = resources.load_image("texturas/grass.png", true);
        Scene scene;
        scene.load(aircraft_model, sky_faces, grass);

        CameraSystem camera(800, 600); //armamos la relación de aspecto de la cámara 800x600 lo mismo que usamos en glfwCreateWindow

        GameLogic game;

        Hud hud;

        InputHandler input;

        // crea FDM con los datos del avión (masa, alas, motor y avanza 1/120s)
        dlfdm::FDMSolver fdm(dlfdm::jettrainer::load_model());

        //punto de equilibrio kISA5000TAS150 -> avión volando recto nivelado a 5000m y 150ms
        dlfdm::TrimPoint trim = dlfdm::jettrainer::get_trim_condition(dlfdm::jettrainer::TrimCondition::kISA5000TAS150);

        //cargamos estado en FDM
        fdm.setState(trim.state);
        // los mandos de equilibrio van a InputHandler, junto con el estado que cargamos en el FDM (07 p. 20).
        input.set_controls(trim.controls);

        const double step = 1.0 / 120.0;        // frecuencia, 8,33ms
        double previous_time = glfwGetTime();   // el reloj en el cuadro anterior. devuelve los segundos que pasaron desde que arrancó GLFW, con decimales.
        double accumulator = 0.0;               

        // Bucle principal, se repite hasta que se cierra la ventana
        while (exit_code == 0   &&  !glfwWindowShouldClose(window)) {
            glfwPollEvents(); // GLFW procesa los eventos

            // si el callback anotó un tamaño nuevo, le pasamos el tamaño a la cámara para que recalcule la proyección,
            // y bajamos la bandera para hacerlo una sola vez.
            if (g_resized) {
                camera.set_viewport(g_width, g_height);
                g_resized = false;
            }


            //fdm
            double now = glfwGetTime();
            double frame_dt = now - previous_time;      // cuánto tiempo real pasó desde el cuadro anterior
            previous_time = now;
            input.update(window, (float)frame_dt);   // leemos el mouse y el teclado.
            accumulator += std::min(frame_dt, 0.25);    // a la alcancía, con el tope de 0,25 s
            while (accumulator >= step) {               // mientras alcance para un paso
                fdm.update(input.controls());                   // un paso del FDM, de 8,33 ms
                accumulator -= step;
            }
            //

            //hud
            hud::FlightData flight = to_flight_data(fdm.getState()); //datos de vuelo en pies, nudos y grados.
            hud.update(flight);

            // actualizamos la pose del avion con el fdm
            scene.update(to_world(fdm.getState()));

            //le pasamos la posición del avion que scene.update acaba de actualizar. 
            //Va antes de la cámara y del dibujo para que, cuando en el paso pintemos los cubos, el color ya corresponda a este cuadro.
            game.update(scene.aircraft().position());

            //camera.update(glm::vec3(0.0f), input.camera_cmd());    // la cámara suma los deltas. EL objetivo es 0,0,0 xq pusimos el avión ahi.
            //camera.update(scene.aircraft().position(), input.camera_cmd()); // ahora el objetivo es la posición donde este el avion.

            if (g_switch_camera){
                camera.next_mode();
                g_switch_camera = false;
            }
            //camera.update(scene.aircraft().model(), input.camera_cmd()); // le tenemos que pasar el modelo completo a la camara para que pueda situarse la camara de la cabina y de atras.
            //arreglo vibración cabina. corremos todo para que el avión quede en el origen, así los números son chicos y no vibran debido a errores con float.
            const glm::mat4 shift = glm::translate(glm::mat4(1.0f), -scene.aircraft().position());
            camera.update(shift * scene.aircraft().model(), input.camera_cmd());

            renderer.draw(scene, camera.data(), game.state(), hud,g_hud_is_on, g_night, wing_lights_are_on(now));    // dibujamos con la vista nueva
            glfwSwapBuffers(window);                               // mostramos el cuadro
        }
    }
    // Liberar los recursos
    glfwDestroyWindow(window);
    glfwTerminate();
    return exit_code; //0 si salió bien, != 0 si la compilación de los shaders falló.
}
