//Tiene tres diferencias con Mesh. Guarda solo posiciones vec2, 
//sin normal ni coordenadas de textura. No tiene EBO, porque cada línea son dos puntos seguidos y 
//se dibuja con glDrawArrays, sin índices. Y se actualiza en cada cuadro en vez de cargarse una sola vez.

#pragma once
#include <vector>
#include <glm/glm.hpp>


class LineBuffer{
public:


    LineBuffer() = default;  
    ~LineBuffer();    

    LineBuffer(const LineBuffer&) = delete;              
    LineBuffer& operator=(const LineBuffer&) = delete;
    
    void create(void); // crea el VAO y VBO vacios.

    void update(const std::vector<glm::vec2>& points); // sube los puntos de este cuadro.

    unsigned int vao(void) const {
        return vao_;
    }

    int count(void) const {
        return count_;
    }
    
private:

    unsigned int vao_ {0U}, vbo_ {0U};
    int count_ {0};  


};