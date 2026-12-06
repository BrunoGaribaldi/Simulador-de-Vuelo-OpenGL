#include "mundo/camera_system.h"
#include <glm/gtc/matrix_transform.hpp> // aca viene glm::perspective, lookAt y translate
#include <algorithm>                    // std::clamp
#include <cmath>                        // std::cos y std::sin


CameraSystem::CameraSystem(int width, int height){
    // la proyección inicial, con el tamaño de la ventana.
    set_viewport(width, height);

    // la vista inicial. El objetivo es el origen, donde está el avión, y el comando vacío no mueve nada,
    // así que la cámara queda en el yaw, el pitch y la distancia iniciales.
    update(glm::vec3(0.0f), CameraCommand{});
}

void CameraSystem::update(glm::vec3 target, const CameraCommand& cmd){

    yaw_ = yaw_ + cmd.yaw_delta; // el yaw no lo acotamos porque puede girar los 360 grados.

    pitch_ = std::clamp(pitch_ + cmd.pitch_delta, glm::radians(-85.0f), glm::radians(85.0f)); // al cabeceo lo acotamos entre -85 y 85 xq con la camara justo arriba
                                                                                              //Con la cámara justo arriba, la dirección en la que mira queda paralela a up, el producto vectorial da cero y la matriz se rompe.

    distance_ = std::clamp(distance_ + cmd.dist_delta, 12.0f, 150.0f); // la distancia la acotamos entre 12 y 150 metros. Con 12 metros no te metes en un avión de 9m y con 150m todavía se ve.

    // recorda que eye lo calculabamos como objetivo+d(cosp cosy, sinp, cosp siny)
    // el objetivo es el punto al que mira la camara, en nuestro caso target. d es la distancia, o sea distance_.
    // Lo que esta entre parentesis es una dirección, un vector de largo 1 que sale del objetivo y apunta hacia donde va a estar la cámara.
    glm::vec3 direction(std::cos(pitch_) * std::cos(yaw_),
                        std::sin(pitch_),
                        std::cos(pitch_) * std::sin(yaw_));

    // estiramos la dirección hasta que mida distance_ y la sumamos al objetivo.
    glm::vec3 eye = target + distance_ * direction;

    // la cámara orbital siempre mira al objetivo, con la cabeza hacia +Y.
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    data_.view = glm::lookAt(eye, target, up);
    data_.eye = eye;
}

void CameraSystem::set_viewport(int width, int height){
    // al minimizar la ventana el alto puede ser 0, y el aspect dividiría por cero.
    if (height > 0) {
        // perspective(fovy, aspect, near, far)
        data_.projection = glm::perspective(glm::radians(45.0f), (float)width / height, 1.0f, 30000.0f); // near a 1 m, lo más lejos posible para la precisión del depth buffer, y far a 30 km, para ver el terreno de 20 km de lado hasta la otra punta en diagonal.
    }
}
