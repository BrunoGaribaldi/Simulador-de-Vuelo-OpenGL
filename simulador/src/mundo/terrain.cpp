#include "mundo/terrain.h"
#include <glm/gtc/matrix_transform.hpp>   // trae glm::translate
#include <cmath>

float terrain_height(float x, float z){
    const float two_pi = 6.2831853f;
    float h = 3750.0f; // la altura del medio de la meseta.
    h += 450.0f * std::sin(x * two_pi / 5000.0f) * std::cos(z * two_pi / 6000.0f); // onda grande para las montañas
    h += 200.0f * std::sin(x * two_pi / 1700.0f + 1.0f) * std::sin(z * two_pi / 2100.0f); // onda mediana para las colinas encima de las montañas
    h += 80.0f * std::sin(x * two_pi / 900.0f + 2.0f) * std::cos(z * two_pi / 1300.0f); // onda chica para detalle.
    return h;
}

void Terrain::load(void){

    const unsigned int N = 400;           // celdas por lado
    const float spacing = 50.0f;          // distancia entre vértices, en metros. 400 x 50 = 20 km de lado
    //const float base_height = 3000.0f;    // altura del piso. En el paso 4 la altura va a salir de una función
                                            // la reemplazo por la función de terrain_height

    // la malla en RAM, que después sube Mesh a la placa.
    MeshData data;

    // los vértices. i recorre las filas y j las columnas.
    // Van hasta <= N porque N celdas por lado necesitan N + 1 vértices por lado.
    for (unsigned int i = 0; i <= N; i++) {
        for (unsigned int j = 0; j <= N; j++) {
            float x = j * spacing;
            float z = i * spacing;
            // posición, normal en 0 porque la calculamos después de armar los triángulos, y coordenadas de textura en 0 por ahora.
            data.vertices.push_back(Vertex{glm::vec3(x, terrain_height(x,z), z), glm::vec3(0.0f), glm::vec2(0.0f)});
        }
    }

    // los índices. Ahora se recorren las celdas, por eso van hasta < N.
    // Los vértices se guardaron fila por fila, y cada fila tiene N + 1.
    // Entonces el vértice de la fila i y la columna j es el número i * row + j.
    //
    //          j        j+1
    //   i      a ------ b
    //          |  \     |
    //          |    \   |
    //   i+1    d ------ c
    //
    const unsigned int row = N + 1;
    for (unsigned int i = 0; i < N; i++) {
        for (unsigned int j = 0; j < N; j++) {
            unsigned int a = i * row + j;
            unsigned int b = i * row + (j + 1);
            unsigned int d = (i + 1) * row + j;
            unsigned int c = (i + 1) * row + (j + 1);

            // dos triángulos por celda, que comparten la diagonal a-c. Mirando desde arriba van en sentido
            // antihorario, que OpenGL toma como la cara de adelante. Importa cuando prendamos el culling.
            // insert agrega los tres números al final, como tres push_back seguidos.
            data.indices.insert(data.indices.end(), {a, d, c});
            data.indices.insert(data.indices.end(), {a, c, b});
        }
    }

    // las normales. La normal de un vértice es el promedio de las normales
    // de los triángulos que lo usan. Primero cada triángulo le suma su normal a sus tres vértices.
    // Recorremos los índices de a tres, porque cada grupo de tres es un triángulo.
    for (unsigned int k = 0; k < data.indices.size(); k += 3) {
        // los números de los tres vértices del triángulo
        unsigned int i0 = data.indices[k];
        unsigned int i1 = data.indices[k + 1];
        unsigned int i2 = data.indices[k + 2];

        // sus posiciones
        glm::vec3 p0 = data.vertices[i0].position;
        glm::vec3 p1 = data.vertices[i1].position;
        glm::vec3 p2 = data.vertices[i2].position;

        // p1 - p0 y p2 - p0 son dos lados del triángulo. El producto vectorial da un vector perpendicular
        // a los dos, o sea la normal de la cara. Como los vértices van en sentido antihorario mirando
        // desde arriba, apunta hacia arriba. normalize la deja de largo 1.
        glm::vec3 n = glm::normalize(glm::cross(p1 - p0, p2 - p0));

        // se la sumamos a cada uno de sus tres vértices. Un vértice del medio junta la de seis triángulos.
        data.vertices[i0].normal += n;
        data.vertices[i1].normal += n;
        data.vertices[i2].normal += n;
    }

    // después normalizamos cada suma. Queda de largo 1 y apunta en la dirección promedio.
    // El & hace que v sea el vértice de la lista y no una copia, así el cambio queda guardado.
    for (Vertex& v : data.vertices) {
        v.normal = glm::normalize(v.normal);
    }

    // subimos la malla a la placa.
    mesh_.load(data);

    // un verde apagado, sin brillo, porque el pasto no brilla.
    material_ = Material{glm::vec3(0.35f, 0.45f, 0.25f), glm::vec3(0.0f), 1.0f};

    // la grilla va de (0, 0) a (20000, 20000). La corremos la mitad del lado en X y en Z
    // para que quede centrada debajo del avión, que está en x = 0 y z = 0.
    const float half = N * spacing / 2.0f;
    model_ = glm::translate(glm::mat4(1.0f), glm::vec3(-half, 0.0f, -half));
}
