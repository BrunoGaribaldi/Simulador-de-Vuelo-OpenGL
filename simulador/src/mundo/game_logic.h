#pragma once
#include "common/circuit_state.h"   // trae CircuitState, los checkpoints, el próximo y si se completó

// GameLogic lleva el circuito. Guarda dónde está cada checkpoint y en cada cuadro se fija
// si el avión llegó al próximo. Renderer lee el estado para pintar los cubos.
class GameLogic{

public:

    // carga las cinco posiciones de los checkpoints. next y completed ya arrancan en 0 y en false.
    GameLogic();

    // se llama una vez por cuadro. Mide la distancia del avión al próximo checkpoint
    // y, si está adentro de la zona, pasa al siguiente.
    void update(const glm::vec3& aircraft_position);

    // devuelve el estado del circuito, que van a leer main y Renderer.
    // Es una referencia constante, así no se copia y nadie lo puede cambiar desde afuera.
    const CircuitState& state(void) const {
        return state_;
    }

private:

    CircuitState state_;        // los checkpoints, cuál es el próximo y si se completó el circuito.
    float radius_ = 150.0f;     // radio de la zona de cada checkpoint, en metros. Más cerca que esto cuenta como alcanzado.

};
