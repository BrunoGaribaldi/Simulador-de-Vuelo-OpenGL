#include "vuelo/input_handler.h"
#include <algorithm>   // std::clamp, std::min y std::max

// Funcion para que la palanca vuelva sola al centro al soltar la tecla.
// acerca value a target de a un paso, sin pasarse. Si value está abajo le suma el paso y si está arriba se lo resta.
// Cuando llega a target se queda ahí. 
float move_toward(float value, float target, float step){
    if (value < target) {
        return std::min(value + step, target);
    }
    return std::max(value - step, target);
}

void InputHandler::update(GLFWwindow* window, float dt){

    // sensibilidad. Pasa de píxeles a radianes para el giro, y de píxeles a unidades del mundo para el zoom.
    const float rotate_speed = 0.005f;   // con 628 píxeles se da media vuelta
    const float zoom_speed = 0.2f;       // lo cambiamos respecto al 0.05 porque sino teniamos que arrastrar mucho. Ahora la distancia está en metros y va de 12 a 150, así que con 200 píxeles la cámara se mueve 40 m.

    // POLLING. Le preguntamos a GLFW dónde está el mouse ahora, en píxeles.
    // La y crece hacia abajo, al revés que en OpenGL.
    double x, y;
    glfwGetCursorPos(window, &x, &y);

    // cuánto se movió desde el cuadro anterior.
    float dx = (float)(x - last_x_);
    float dy = (float)(y - last_y_);

    // guardamos la posición para el cuadro siguiente.
    last_x_ = x;
    last_y_ = y;

    // empezamos con un comando vacío. Si no se aprieta ningún botón, la cámara no se mueve.
    camera_cmd_ = CameraCommand{};

    // botón izquierdo, girar. A la derecha crece el yaw y hacia abajo crece el pitch,
    // así se siente como agarrar el avión y girarlo.
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        camera_cmd_.yaw_delta = dx * rotate_speed;
        camera_cmd_.pitch_delta = dy * rotate_speed;
    }

    // botón derecho, zoom. Hacia arriba dy es negativo, la distancia baja y la cámara se acerca.
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        camera_cmd_.dist_delta = dy * zoom_speed;
    }



    // para el fdm. constantes, lo mismo que hicimos para el mouse. 
    const float elevator_rate = 0.05f;   // rad/s
    const float aileron_rate = 0.05f;    // rad/s
    const float rudder_rate = 0.1f;      // rad/s
    const float throttle_rate = 0.2f;    // por segundo

    // velocidad con la que la palanca y los pedales vuelven al centro, el doble de lo que se mueven.
    // Es como el resorte de una palanca real. Esto no está en las slides, lo agregamos para poder manejar con teclado.
    const float elevator_return = 1.1f;  // rad/s
    const float aileron_return = 1.1f;   // rad/s
    const float rudder_return = 1.2f;    // rad/s

    // Es polling, igual que glfwGetMouseButton, y devuelve GLFW_PRESS si la tecla está apretada

    // en el cabeceo, el alabeo y la guiñada, si hay una tecla apretada el mando se mueve con la rampa,
    // y si no hay ninguna vuelve de a poco al centro, que es el mando de equilibrio guardado en trim_.

    //cabeceo
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)        controls_.elevator += elevator_rate * dt;
    else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) controls_.elevator -= elevator_rate * dt;
    else controls_.elevator = move_toward(controls_.elevator, trim_.elevator, elevator_return * dt);

    //alabeo
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)       controls_.aileron -= aileron_rate * dt;
    else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) controls_.aileron += aileron_rate * dt;
    else controls_.aileron = move_toward(controls_.aileron, trim_.aileron, aileron_return * dt);

    //guiñada. 
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)      controls_.rudder += rudder_rate * dt;
    else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) controls_.rudder -= rudder_rate * dt;
    else controls_.rudder = move_toward(controls_.rudder, trim_.rudder, rudder_return * dt);

    //acelerador. Este no vuelve al centro, se queda donde lo dejás, como la palanca de potencia de un avión real.
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) controls_.throttle += throttle_rate * dt;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) controls_.throttle -= throttle_rate * dt;

    // los límites de cada mando, que son los del avión de la cátedra (jettrainer.cpp). Sin esto, con la tecla apretada el mando crece sin parar.
    controls_.elevator = std::clamp(controls_.elevator, glm::radians(-25.0f), glm::radians(15.0f));
    controls_.aileron = std::clamp(controls_.aileron, glm::radians(-20.0f), glm::radians(20.0f));
    controls_.rudder = std::clamp(controls_.rudder, glm::radians(-30.0f), glm::radians(30.0f));
    controls_.throttle = std::clamp(controls_.throttle, 0.0f, 1.0f);

}
