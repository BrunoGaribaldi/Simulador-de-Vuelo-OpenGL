#pragma once
#include <GLFW/glfw3.h>            // trae GLFWwindow y las funciones para leer el mouse
#include "common/camera_data.h"    // trae CameraCommand, lo que entrega esta clase
#include <dlfdm/defines.h>          // para el fdm trae dlfdm::ControlInputs. Va acá porque la clase lo usa.


// InputHandler lee el mouse y lo traduce a un CameraCommand.
// No mueve la cámara y no conoce a CameraSystem. main le pasa el comando a la cámara..
// También lee el teclado y mueve los cuatro mandos del avión con rampas (07 p. 19 a 21).
class InputHandler{

public:

    // lee el mouse por polling y arma el comando de este cuadro. Se llama una vez por cuadro.
    // le agregamos el dt para el fdm
    void update(GLFWwindow* window, float dt);

    // devuelve el comando de este cuadro. Es una copiay no referencia, porque son solo tres float.
    CameraCommand camera_cmd(void) const {
        return camera_cmd_;
    }

    const dlfdm::ControlInputs& controls(void) const{// devuelve los controles.
        return controls_;
    } 

    // carga los controles. main la llama antes del bucle con los mandos de equilibrio (07 p. 20).
    void set_controls(const dlfdm::ControlInputs& c){
        controls_ = c;
        trim_= c; //posición inicial
    }

private:

    CameraCommand camera_cmd_;   // los deltas de este cuadro. Si no se aprieta ningún botón, quedan en 0.
    
    // posición del mouse en el cuadro anterior, en píxeles. Son double porque así la da glfwGetCursorPos.
    double last_x_ {0.0};
    double last_y_ {0.0};
    dlfdm::ControlInputs controls_ {};   // los cuatro mandos que se le pasan al FDM. Arrancan en 0 hasta set_controls.

    dlfdm::ControlInputs trim_ {}; // posición equilibrio o cero. Vendría a ser el centro de la palanca y ruther.
};
