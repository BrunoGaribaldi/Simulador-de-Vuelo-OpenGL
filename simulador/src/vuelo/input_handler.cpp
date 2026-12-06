#include "vuelo/input_handler.h"


void InputHandler::update(GLFWwindow* window){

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
}
