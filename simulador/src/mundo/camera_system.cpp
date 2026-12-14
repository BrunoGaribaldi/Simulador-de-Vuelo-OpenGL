#include "mundo/camera_system.h"
#include <glm/gtc/matrix_transform.hpp> // aca viene glm::perspective, lookAt y translate
#include <algorithm>                    // std::clamp
#include <cmath>                        // std::cos y std::sin


CameraSystem::CameraSystem(int width, int height){
    // la proyección inicial, con el tamaño de la ventana.
    set_viewport(width, height);

    // la vista inicial. El objetivo es el origen, donde está el avión, y el comando vacío no mueve nada,
    // así que la cámara queda en el yaw, el pitch y la distancia iniciales.
    update(glm::mat4(1.0f), CameraCommand{});
}

void CameraSystem::update (const glm::mat4& aircraft_model , const CameraCommand& cmd)
{

    float near_plane;
    glm::vec3 eye;
    glm::vec3 center; 
    glm::vec3 up;

    if (mode_ == CameraMode::Cockpit){
        near_plane = 0.2f;
        // la cabina. Son puntos del OBJ pasados por la matriz de modelo, así la cámara se mueve y gira con el avión.
        // el ojo va en el asiento de adelante y mira a un punto una unidad más adelante, porque en el OBJ la nariz apunta a -X.
        eye = glm::vec3(aircraft_model * glm::vec4(-0.8f, 0.05f, 0.0f, 1.0f));
        center = glm::vec3(aircraft_model * glm::vec4(-1.8f, 0.05f, 0.0f, 1.0f));
        // up es una dirección y no un punto, por eso lleva 0 al final. Así gira con el avión pero no se traslada.
        up = glm::vec3(aircraft_model * glm::vec4(0.0f, 1.0f, 0.0f, 0.0f));

    }else if (mode_ == CameraMode::Chase){

        near_plane = 1.0f;
        eye = glm::vec3(aircraft_model * glm::vec4(10.0f, 3.00f, 0.0f, 1.0f));
        center = glm::vec3(aircraft_model * glm::vec4(-5.0f, 1.0f, 0.0f, 1.0f));
        // up es una dirección y no un punto, por eso lleva 0 al final. Así gira con el avión pero no se traslada.
        up = glm::vec3(aircraft_model * glm::vec4(0.0f, 1.0f, 0.0f, 0.0f));

    }else{
        near_plane = 1.0f;
        // la orbital. Los deltas del mouse se suman solo acá, así en las otras vistas el mouse no la mueve.
        // esto me deja la traslación del avión. Multiplicar la matriz por (0, 0, 0, 1) te devuelve la cuarta columna, que es la traslación. O sea, el lugar del mundo donde está el avión.
        glm::vec3 target = glm::vec3(aircraft_model * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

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
        eye = target + distance_ * direction;

        // la cámara orbital siempre mira al objetivo, con la cabeza hacia +Y.
        center = target;
        up = glm::vec3(0.0f, 1.0f, 0.0f);
    }

    // las tres vistas terminan igual. Cada rama dejó listos eye, center y up.
    data_.view = glm::lookAt(eye, center, up);
    // lo más lejos posible para la precisión del depth buffer, y far a 30 km. Los planos dependen de la camara.
    // podriamos no cambiarla en cada cuadro, pero igual es barata de hacer.
    data_.projection = glm::perspective(glm::radians(45.0f), aspect_, near_plane, 30000.0f);
    data_.eye = eye;

    data_.aspect = aspect_;

    data_.draw_canopy = (mode_ != CameraMode::Cockpit);


}

void CameraSystem::set_viewport(int width, int height){
    // al minimizar la ventana el alto puede ser 0, y el aspect dividiría por cero.
    if (height > 0) {
        // perspective(fovy, aspect, near, far)
        //data_.projection = glm::perspective(glm::radians(45.0f), (float)width / height, 1.0f, 30000.0f); 
        //ahora lo calculamos en el update.
        aspect_ = (float)width / height;
    }

}

void CameraSystem::next_mode(void){
    if (mode_ == CameraMode::Chase) {mode_ = CameraMode::Cockpit;}
    else if (mode_ == CameraMode::Cockpit) {mode_ = CameraMode::Orbit;}
    else  {mode_ = CameraMode::Chase;}
}
