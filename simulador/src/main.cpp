#include <iostream>

// GLAD se incluye antes que GLFW
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "common/resource_manager.h"
#include "graficos/shader.h"
#include "mundo/camera_system.h"
#include "mundo/scene.h"
#include "graficos/renderer.h"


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

    //supersampling
    glfwWindowHint(GLFW_SAMPLES, 16);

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

    // estas lineas de codigo son clave. Nosotros tenemos que llamar si o si a glfwDestroyWindow y a glfwTerminate al terminar un programa, sea por el motivo que sea.
    // si la compilación falla, no puedo hacer un return 1 xq terminaria el sistema sin llamar a las funciones esas. Entonces, ahora al bucle principal le agregamos exit_code == 0   && como condicion
    // para que no entre al bucle si falló la compilación.
    // Las mallas van dentro por dos motivos. 1 por el mismo motivo que solid_shader, el segundo motivo es que tiene que crearse despues de gladLoadGL
    // porque cada funcion gl es un puntero que GLAD llena al cargarse y si glad no está cargado y llamás ponele glCreateBuffers, el puntero está vacio.
    int exit_code = 0;
    {

        Renderer renderer;
        if (!renderer.init(solid_source)) {
            exit_code = 1;
        }

        Scene scene;
        scene.load(aircraft_model);

        CameraSystem camera(800, 600); //armamos la relación de aspecto de la cámara 800x600 lo mismo que usamos en glfwCreateWindow

        // Bucle principal, se repite hasta que se cierra la ventana
        while (exit_code == 0   &&  !glfwWindowShouldClose(window)) {
            renderer.draw(scene, camera.data());
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }
    // Liberar los recursos
    glfwDestroyWindow(window);
    glfwTerminate();
    return exit_code; //0 si salió bien, != 0 si la compilación de los shaders falló.
}
