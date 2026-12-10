#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <hud/huddef.h>

class Hud{

public:

    void update(const hud::FlightData& data);// arma las lineas de un cuadro.

    const std::vector<glm::vec2>& lines(void) const{
        return lines_;
    }

    glm::vec2 rotate(glm::vec2 p, float angle) const;

private:

    std::vector<glm::vec2> lines_; // una lista de puntos, de a dos por linea.
    void add_line(glm::vec2 a, glm::vec2 b); //agrega una linea

    //recibe el número, la esquina de abajo a la derecha donde termina y el ancho y alto de cada dígito.
    void add_number(int value, glm::vec2 right_bottom, float w, float h);
};