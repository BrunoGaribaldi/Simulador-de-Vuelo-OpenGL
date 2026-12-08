#include "common/primitives.h"

MeshData primitives::cube(void){

    // Medio lado en cada eje: el cubo va de -h a +h (centrado en el origen).
    // El cubo mide 1 de lado. El tamaño de cada checkpoint lo da su matriz de modelo.
    const float hx = 0.5f;
    const float hy = 0.5f;
    const float hz = 0.5f;

    MeshData data;

    // 6 caras x 4 esquinas = 24 vertices.
    //
    // Sigue teniendo 24 y no 8 aunque haya salido el color: ahora el atributo
    // que NO coincide entre caras es la NORMAL. Cada cara mira para un lado
    // distinto, asi que una esquina geometrica compartida por tres caras son
    // igual tres vertices. Cambio el atributo que los separa, no la cuenta.
    //
    // Las 4 esquinas de cada cara van en sentido antihorario mirando la cara
    // desde AFUERA, arrancando siempre por la de abajo a la izquierda. Como
    // ese orden relativo es el mismo en las 6, las coordenadas de textura son
    // las mismas cuatro en todas: cada cara mapea la imagen completa.
    data.vertices = {
        //     posicion                 normal                  textura
        // ---- FRENTE (+Z) ----
        { { -hx, -hy,  hz },   {  0.0f,  0.0f,  1.0f },   { 0.0f, 0.0f } },
        { {  hx, -hy,  hz },   {  0.0f,  0.0f,  1.0f },   { 1.0f, 0.0f } },
        { {  hx,  hy,  hz },   {  0.0f,  0.0f,  1.0f },   { 1.0f, 1.0f } },
        { { -hx,  hy,  hz },   {  0.0f,  0.0f,  1.0f },   { 0.0f, 1.0f } },

        // ---- ATRAS (-Z) ----
        { {  hx, -hy, -hz },   {  0.0f,  0.0f, -1.0f },   { 0.0f, 0.0f } },
        { { -hx, -hy, -hz },   {  0.0f,  0.0f, -1.0f },   { 1.0f, 0.0f } },
        { { -hx,  hy, -hz },   {  0.0f,  0.0f, -1.0f },   { 1.0f, 1.0f } },
        { {  hx,  hy, -hz },   {  0.0f,  0.0f, -1.0f },   { 0.0f, 1.0f } },

        // ---- DERECHA (+X) ----
        { {  hx, -hy,  hz },   {  1.0f,  0.0f,  0.0f },   { 0.0f, 0.0f } },
        { {  hx, -hy, -hz },   {  1.0f,  0.0f,  0.0f },   { 1.0f, 0.0f } },
        { {  hx,  hy, -hz },   {  1.0f,  0.0f,  0.0f },   { 1.0f, 1.0f } },
        { {  hx,  hy,  hz },   {  1.0f,  0.0f,  0.0f },   { 0.0f, 1.0f } },

        // ---- IZQUIERDA (-X) ----
        { { -hx, -hy, -hz },   { -1.0f,  0.0f,  0.0f },   { 0.0f, 0.0f } },
        { { -hx, -hy,  hz },   { -1.0f,  0.0f,  0.0f },   { 1.0f, 0.0f } },
        { { -hx,  hy,  hz },   { -1.0f,  0.0f,  0.0f },   { 1.0f, 1.0f } },
        { { -hx,  hy, -hz },   { -1.0f,  0.0f,  0.0f },   { 0.0f, 1.0f } },

        // ---- ARRIBA (+Y) ----
        { { -hx,  hy,  hz },   {  0.0f,  1.0f,  0.0f },   { 0.0f, 0.0f } },
        { {  hx,  hy,  hz },   {  0.0f,  1.0f,  0.0f },   { 1.0f, 0.0f } },
        { {  hx,  hy, -hz },   {  0.0f,  1.0f,  0.0f },   { 1.0f, 1.0f } },
        { { -hx,  hy, -hz },   {  0.0f,  1.0f,  0.0f },   { 0.0f, 1.0f } },

        // ---- ABAJO (-Y) ----
        { { -hx, -hy, -hz },   {  0.0f, -1.0f,  0.0f },   { 0.0f, 0.0f } },
        { {  hx, -hy, -hz },   {  0.0f, -1.0f,  0.0f },   { 1.0f, 0.0f } },
        { {  hx, -hy,  hz },   {  0.0f, -1.0f,  0.0f },   { 1.0f, 1.0f } },
        { { -hx, -hy,  hz },   {  0.0f, -1.0f,  0.0f },   { 0.0f, 1.0f } },
    };

    // Por cada cara, sus 2 triangulos: 0-1-2 y 0-2-3 relativos al primer
    // vertice de esa cara. Comparten la diagonal y mantienen el antihorario.
    data.indices.reserve(36U);

    for (unsigned int b = 0U; b < 24U; b += 4U) {
        data.indices.push_back(b + 0U);
        data.indices.push_back(b + 1U);
        data.indices.push_back(b + 2U);

        data.indices.push_back(b + 0U);
        data.indices.push_back(b + 2U);
        data.indices.push_back(b + 3U);
    }

    return data;

}