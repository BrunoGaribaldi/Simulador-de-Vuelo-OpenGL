#pragma once
#include <GLFW/glfw3.h>            // trae GLFWwindow y las funciones para leer el mouse
#include "common/camera_data.h"    // trae CameraCommand, lo que entrega esta clase


// InputHandler lee el mouse y lo traduce a un CameraCommand.
// No mueve la cámara y no conoce a CameraSystem. main le pasa el comando a la cámara..
// Por ahora solo lee el mouse. El teclado para el avión se agrega en la etapa 5.
class InputHandler{

public:

    // lee el mouse por polling y arma el comando de este cuadro. Se llama una vez por cuadro.
    void update(GLFWwindow* window);

    // devuelve el comando de este cuadro. Es una copiay no referencia, porque son solo tres float.
    CameraCommand camera_cmd(void) const {
        return camera_cmd_;
    }

private:

    CameraCommand camera_cmd_;   // los deltas de este cuadro. Si no se aprieta ningún botón, quedan en 0.

    // posición del mouse en el cuadro anterior, en píxeles. Son double porque así la da glfwGetCursorPos.
    double last_x_ {0.0};
    double last_y_ {0.0};
};
