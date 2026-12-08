#pragma once
#include "common/mesh_data.h"   // trae MeshData, la malla en RAM que devuelven las funciones


namespace primitives {

    // devuelve un cubo de lado 1 centrado en el origen, que va de -0,5 a 0,5 en cada eje.
    // Tiene 24 vértices y 36 índices
    MeshData cube(void);

}
