#include "graficos/line_buffer.h"
#include <glad/gl.h>


LineBuffer::~LineBuffer(){

    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);

}

void LineBuffer::create(void){

    glCreateBuffers(1, &vbo_);
    glCreateVertexArrays(1, &vao_);

    glVertexArrayVertexBuffer(vao_, 0, vbo_, 0, sizeof(glm::vec2)); //enchufamos el vbo en el 0 del vao EL salto de un punto al siguiente son 8 bytes, 
                                                                    //el tamaño de un vec2
    glVertexArrayAttribFormat(vao_, 0, 2, GL_FLOAT, GL_FALSE, 0);

    glVertexArrayAttribBinding(vao_, 0, 0);

    glEnableVertexArrayAttrib(vao_, 0); // lo prendemos.

}


void LineBuffer::update(const std::vector<glm::vec2>& points){

    glNamedBufferData(vbo_, points.size() * sizeof(glm::vec2), points.data(), GL_DYNAMIC_DRAW); //GL_DYNAMIC_DRAW le avisa a la placa de que 
                                                                                                // los datos cambian seguido, en vez de GL_STATIC_DRAW de Mesh que
                                                                                                // es para datos que no cambian.
    count_ = (int)points.size(); // cantidad de puntos.
    
}