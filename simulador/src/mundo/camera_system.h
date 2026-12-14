#pragma once
#include "common/camera_data.h"

// las 3 vistas de la cámara. chase es la de atras, cockpit cabina y orbit la orbital.
enum class CameraMode { Cockpit, Chase, Orbit };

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
    //void update (glm::vec3 target, const CameraCommand& cmd);

    //hasta ahora el target era el avión siempre igual para la orbital y ese target era la posición, y orbital no necesita mas.
    // el tema es que las otras dos cámaras si necestian, entonces les tenemos que pasar la inclinación del avion.
    //Todo eso ya está junto en la matriz de modelo que arma set_pose, con la posición, los tres ángulos y la escala. 
    //Así que en vez de la posición le vamos a pasar esa matriz. 
    void update (const glm::mat4& aircraft_model , const CameraCommand& cmd);

    // recalcula la proyección con el tamaño nuevo de la ventana. Se llama cuando cambia el tamaño.
    void set_viewport(int width, int height);

    //cambio de camara.
    void next_mode(void);

private:

    CameraData data_;   // la vista y la proyección. Las arman update y set_viewport.

    // la órbita. Los ángulos van en radianes y la distancia en unidades del mundo.
    // valores iniciales. La cámara arranca adelante y a la derecha del avión.
    float yaw_ = glm::radians(-60.0f);
    float pitch_ = glm::radians(20.0f);
    float distance_ = 25.0f;

    //cámara activada.
    CameraMode mode_ = CameraMode::Chase;

    //inicializado en cero, despues el main con set_viewport lo pisa.
    float aspect_ = 0.0f;

};
