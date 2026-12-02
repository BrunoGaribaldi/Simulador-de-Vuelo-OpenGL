#pragma once                    // evita que este archivo se incluya dos veces en el mismo .cpp
#include "common/mesh_data.h"   // trae Vertex y MeshData, que usa load


// Mesh es dueña de los tres objetos de OpenGL de una malla, el VAO, el VBO y el EBO.
// Copia los datos de un MeshData a la memoria de la placa, pero no dibuja.
class Mesh{

public:

    Mesh() = default;                         // crea una malla vacía, con todos los números en 0
    ~Mesh();                                  // destructor, libera el VAO y los buffers cuando la malla deja de existir
    Mesh(const Mesh&) = delete;               // prohíbe crear una malla copiando otra, porque habría dos dueños de los mismos objetos
    Mesh& operator=(const Mesh&) = delete;    // prohíbe copiar una malla en otra que ya existe, por el mismo motivo
    Mesh(Mesh&& other) noexcept;              // crea una malla que toma los objetos de other, y other queda en 0
    Mesh& operator=(Mesh&& other) noexcept;   // hace lo mismo con una malla que ya existe, que primero libera los suyos

    void load(const MeshData& data);          // crea los buffers, les copia los datos y configura el VAO
    void clear(void);                         // borra el VAO y los buffers de la placa y deja todo en 0

    // devuelve el número del VAO, que Renderer va a activar para dibujar.
    // const indica que esta función no modifica la malla.
    unsigned int vao(void) const {
        return vao_;
    }

    // devuelve la cantidad de índices, que Renderer le va a pasar a glDrawElements
    int count(void) const {
        return count_;
    }

private:

    // números que OpenGL les dio al VAO, al VBO y al EBO. El 0 significa que no hay objeto.
    unsigned int vao_ {0U}, vbo_ {0U}, ebo_ {0U};
    int count_ {0};                           // cantidad de índices de la malla, no de vértices ni de triángulos
};
