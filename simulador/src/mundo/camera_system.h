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

private:

    CameraData data_;   // la vista y la proyección. Las arma el constructor.
};
