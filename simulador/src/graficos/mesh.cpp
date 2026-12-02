#include "graficos/mesh.h"   
#include <glad/gl.h>   
#include <cstddef>      


// Borra los tres objetos de la placa y deja la malla vacía.
void Mesh::clear(void)
{
    // Estas funciones pueden borrar varios objetos a la vez. El 1 indica que borramos uno,
    // y &vao_ es la dirección de la variable donde está su número.
    // Si el número es 0 no hacen nada, por eso clear se puede llamar más de una vez.
    glDeleteVertexArrays(1, &vao_);   // borra el VAO
    glDeleteBuffers(1, &vbo_);        // borra el VBO, el buffer de los vértices
    glDeleteBuffers(1, &ebo_);        // borra el EBO, el buffer de los índices
    vao_ = vbo_ = ebo_ = 0U;          // ya no tenemos objetos, así que dejamos los tres números en 0
    count_ = 0;                       // y tampoco quedan índices para dibujar
}

// Destructor. 
Mesh::~Mesh(){
    clear();
}

// Constructor que mueve. Se usa en Mesh b = std::move(a);
Mesh::Mesh(Mesh&& other) noexcept : vao_(other.vao_), vbo_(other.vbo_), ebo_(other.ebo_), count_(other.count_){
     other.vao_ = other.vbo_ = other.ebo_ = 0U;   // other deja de ser dueño, así su destructor no borra nada
     other.count_ = 0;
}

// Asignación que mueve. Se usa en b = std::move(a); cuando b ya existe.
Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other) {
        // 1. liberar el VAO y los buffers propios
        clear();
        // 2. tomar los cuatro datos de other
        vao_ = other.vao_;
        vbo_ = other.vbo_;
        ebo_ = other.ebo_;
        count_ = other.count_;
        // 3. dejar other en 0, para que su destructor no borre nada
        other.vao_ = other.vbo_ = other.ebo_ = 0U;
        other.count_ = 0;
    }
    return *this;   // devuelve esta misma malla
}


void Mesh::load(const MeshData& data){

    // borramos los objetos anteriores por si alguien llama a load 2 veces con la misma malla.
    clear();

    //creamos vbo
    glCreateBuffers(1, &vbo_);

    // nuestros vertices están en un std::vector, no nos sirve hacer sizeof(vertices)
    // el segundo parámetros es cuántos bytes vamos a copiar para reservar el espacio y por eso necesitamos hacer data.vertices.size() * sizeof(Vertex)
    // Desde dónde copiar. data.vertices.data() devuelve la dirección del primer vértice. Un vector guarda sus elementos uno al lado del otro, así que OpenGL puede copiarlos todos juntos
    // un arreglo tiene posición contigua de memoria los datos.
    glNamedBufferData(vbo_, data.vertices.size() * sizeof(Vertex), data.vertices.data(), GL_STATIC_DRAW);


    //creamos ebo
    glCreateBuffers(1, &ebo_);
    glNamedBufferData(ebo_, data.indices.size() * sizeof(unsigned int),data.indices.data(), GL_STATIC_DRAW);


    //creamos vao
    glCreateVertexArrays(1, &vao_);


    // conectamos el vbo al vao
    // el primer 0 es que enchufamos el vbo en la ranura 0 del vao. EL segundo cero es el byte del buffer desde donde se empieza a leer.
    // El sizeof(Vertex) es el stride, osea es lo que permite saltar de vértice a vértice (32 bytes)
    glVertexArrayVertexBuffer(vao_, 0, vbo_, 0, sizeof(Vertex));

    //conectamos el ebo al vao
    glVertexArrayElementBuffer(vao_, ebo_);

    //configuramos position con los 3 pasos
    //(VAO,location del shader,cuantos numeros (posicion tiene xyz), tipo, no, en qué byte empieza) -> offsetof(Vertex, position) devuelve 0, xq está al principio del vertex. normal devuelve 12 xq arranca en el 12, 4*3 = 12 (3 floats de 4 bytes xyz de position)
    glVertexArrayAttribFormat(vao_, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position)); //dice qué forma tiene el dato y dónde empieza.

    //(vao,location,ranura)
    glVertexArrayAttribBinding(vao_, 0, 0);//dice de qué ranura sale.

    glEnableVertexArrayAttrib(vao_, 0);//activamos el atributo

    //configuramos la normal ahora con los mismos 3 pasos
    glVertexArrayAttribFormat(vao_, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
    glVertexArrayAttribBinding(vao_, 1, 0);
    glEnableVertexArrayAttrib(vao_, 1);//activamos la normal (el 1)

    //configuramos tex_coords con los mismos 3 pasos
    glVertexArrayAttribFormat(vao_, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, tex_coords));
    glVertexArrayAttribBinding(vao_, 2, 0);
    glEnableVertexArrayAttrib(vao_, 2);//activamos la tex-coords (el 2)

    count_ = data.indices.size();

}
