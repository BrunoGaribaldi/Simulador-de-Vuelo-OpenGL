#pragma once
#include "common/camera_data.h"


// CameraSystem calcula la matriz de vista y la de proyección, y las guarda en un CameraData.
// No lee el mouse, no dibuja y no sabe qué hay en la escena
class CameraSystem{

public:

    CameraSystem(int width, int height); //constructor. Recibe ancho y alto de la ventana para la relación de aspecto.

    // devuelve las dos matrices, que Renderer va a leer para dibujar.
    // Es una referencia constante, así no se copian y nadie las puede cambiar desde afuera.
    const CameraData& data(void) const {
        return data_;
    }

    // suma los deltas del mouse, los acota y recalcula la vista. Se llama una vez por cuadro.
    // target es el objetivo, el punto alrededor del cual gira la cámara.
    void update (glm::vec3 target, const CameraCommand& cmd);

    // recalcula la proyección con el tamaño nuevo de la ventana. Se llama cuando cambia el tamaño.
    void set_viewport(int width, int height);

private:

    CameraData data_;   // la vista y la proyección. Las arman update y set_viewport.

    // la órbita. Los ángulos van en radianes y la distancia en unidades del mundo.
    float yaw_ = glm::radians(-60.0f);
    float pitch_ = glm::radians(20.0f);
    float distance_ = 10.0f;

};
