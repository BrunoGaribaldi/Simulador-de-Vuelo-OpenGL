#include "vuelo/flight_conversion.h"


WorldPose to_world(const dlfdm::AircraftState& ned){

    WorldPose gl;

    // la posición. En NED, x es el norte, y el este y z apunta hacia abajo.
    // En OpenGL, x es la derecha, que hacemos coincidir con el este, y es arriba y el norte queda hacia -z.
    // En DLFDM la posición se llama inertial_position.
    gl.position.x = ned.inertial_position.y;     // x de OpenGL = este
    gl.position.y = -ned.inertial_position.z;    // y de OpenGL = arriba, que es menos abajo
    gl.position.z = -ned.inertial_position.x;    // z de OpenGL = menos norte

    // La guiñada gira alrededor de "abajo", que en OpenGL es -y, y girar un ángulo alrededor de -y
    // es lo mismo que girar el ángulo negativo alrededor de +y. Con el alabeo pasa igual, porque el norte es -z.
    // El cabeceo gira alrededor del este, que es +x, así que no cambia.
    gl.phi = -ned.phi;        // alabeo
    gl.theta = ned.theta;     // cabeceo
    gl.psi = -ned.psi;        // guiñada

    return gl;
}
