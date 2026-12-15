#include "mundo/hud.h"
#include <cmath>

// agrega una línea a la lista. Van los dos extremos seguidos, que es lo que espera GL_LINES.
void Hud::add_line(glm::vec2 a, glm::vec2 b){
    lines_.push_back(a);
    lines_.push_back(b);
}

// arma todas las líneas de este cuadro. Las coordenadas son del lienzo de 800 x 600 (12 p. 18),
// con el (0, 0) abajo a la izquierda y el centro de la pantalla en (400, 300).
void Hud::update(const hud::FlightData& data){

    // borramos las líneas del cuadro anterior.
    lines_.clear();

    // el símbolo del avión, una W ancha en el centro que marca hacia dónde apunta la nariz.
    // No se mueve nunca. El horizonte se mueve alrededor de él.
    add_line(glm::vec2(340.0f, 300.0f), glm::vec2(380.0f, 300.0f));
    add_line(glm::vec2(380.0f, 300.0f), glm::vec2(390.0f, 290.0f));
    add_line(glm::vec2(390.0f, 290.0f), glm::vec2(400.0f, 300.0f));
    add_line(glm::vec2(400.0f, 300.0f), glm::vec2(410.0f, 290.0f));
    add_line(glm::vec2(410.0f, 290.0f), glm::vec2(420.0f, 300.0f));
    add_line(glm::vec2(420.0f, 300.0f), glm::vec2(460.0f, 300.0f));

    // el recuadro de la velocidad, a la izquierda. Los cuatro lados de un rectángulo.
    add_line(glm::vec2(40.0f, 280.0f), glm::vec2(150.0f, 280.0f));
    add_line(glm::vec2(150.0f, 280.0f), glm::vec2(150.0f, 320.0f));
    add_line(glm::vec2(150.0f, 320.0f), glm::vec2(40.0f, 320.0f));
    add_line(glm::vec2(40.0f, 320.0f), glm::vec2(40.0f, 280.0f));

    // el recuadro de la altitud, a la derecha, con la misma altura.
    add_line(glm::vec2(630.0f, 280.0f), glm::vec2(760.0f, 280.0f));
    add_line(glm::vec2(760.0f, 280.0f), glm::vec2(760.0f, 320.0f));
    add_line(glm::vec2(760.0f, 320.0f), glm::vec2(630.0f, 320.0f));
    add_line(glm::vec2(630.0f, 320.0f), glm::vec2(630.0f, 280.0f));

    const float ppd = 12.6f;
    float r = glm::radians(data.roll);

    for (int a = -90; a <= 90; a += 10){

        float y = (a - data.pitch) * ppd;

        // si el valor absoluto es mayor a 200 para no pasarnos del lienzo.
        //Si el peldaño está a más de 200 píxeles del centro, para arriba o para abajo, 
        //no se dibuja.
        if (std::fabs(y) > 200.0f) continue;  

        if (a==0){ // acá justo sería el horizonte
            add_line(rotate(glm::vec2(-220.0f, y), r), 
                    rotate(glm::vec2(220.0f, y), r));
            continue;
        }else{// los peldaños

            // la patita de las puntas apunta hacia el horizonte. Para abajo en los peldaños
            // de arriba, con a positivo, y para arriba en los de abajo. Así se sabe de un vistazo
            // si se está mirando por encima o por debajo del horizonte.
            float tick = (a > 0) ? -10.0f : 10.0f;

            // dos medias barras con un hueco en el medio, donde queda el símbolo del avión.
            add_line(rotate(glm::vec2(-90.0f, y), r), rotate(glm::vec2(-35.0f, y), r));
            add_line(rotate(glm::vec2(35.0f, y), r), rotate(glm::vec2(90.0f, y), r));

            // las dos patitas, una en cada punta.
            add_line(rotate(glm::vec2(-90.0f, y), r), rotate(glm::vec2(-90.0f, y + tick), r));
            add_line(rotate(glm::vec2(90.0f, y), r), rotate(glm::vec2(90.0f, y + tick), r));

            //Los números de cada escalón.
            add_number(std::abs(a), rotate(glm::vec2(-96.0f, y - 6.0f), r), 7.0f, 12.0f);
            add_number(std::abs(a), rotate(glm::vec2(114.0f, y - 6.0f), r), 7.0f, 12.0f);
        }
    }


    add_number((int)std::round(data.speed), glm::vec2(140.0f, 288.0f), 14.0f, 24.0f);
    add_number((int)std::round(data.altitude), glm::vec2(750.0f, 288.0f), 14.0f, 24.0f);    

}


// x' = 400 + x · cos(r) - y · sin(r)
// y' = 300 + x · sin(r) + y · cos(r)
// r es r es glm::radians(data.roll), el ángulo que queremos girar.
glm::vec2 Hud::rotate(glm::vec2 p, float angle) const{
    return glm::vec2(400.0f + p.x * std::cos(angle) - p.y * std::sin(angle), 
                    300.0f + p.x * std::sin(angle) + p.y * std::cos(angle));
}

// dibuja un número entero con dígitos de 7 segmentos.
// El número termina en right_bottom, la esquina de abajo a la derecha del último dígito,
// y cada dígito mide w de ancho y h de alto.
void Hud::add_number(int value, glm::vec2 right_bottom, float w, float h){

    // qué segmentos prende cada dígito, del 0 al 9. Cada bit es un segmento,
    // el bit 0 es a, el 1 es b y así hasta el 6, que es g. Se leen de derecha a izquierda.
    //se 0b es binario. se ordenan gfedcba
    const int digits[10] = {
        0b0111111,  // 0, todos menos g
        0b0000110,  // 1, b y c
        0b1011011,  // 2
        0b1001111,  // 3
        0b1100110,  // 4
        0b1101101,  // 5
        0b1111101,  // 6
        0b0000111,  // 7
        0b1111111,  // 8, los siete
        0b1101111   // 9
    };

    // los dos extremos de cada segmento, en una celda de 1 x 1 con el (0, 0) abajo a la izquierda.
    const glm::vec2 segments[7][2] = {
        {glm::vec2(0.0f, 1.0f), glm::vec2(1.0f, 1.0f)},   // a, arzriba
        {glm::vec2(1.0f, 1.0f), glm::vec2(1.0f, 0.5f)},   // b, arriba a la derecha
        {glm::vec2(1.0f, 0.5f), glm::vec2(1.0f, 0.0f)},   // c, abajo a la derecha
        {glm::vec2(0.0f, 0.0f), glm::vec2(1.0f, 0.0f)},   // d, abajo
        {glm::vec2(0.0f, 0.0f), glm::vec2(0.0f, 0.5f)},   // e, abajo a la izquierda
        {glm::vec2(0.0f, 0.5f), glm::vec2(0.0f, 1.0f)},   // f, arriba a la izquierda
        {glm::vec2(0.0f, 0.5f), glm::vec2(1.0f, 0.5f)}    // g, el del medio
    };

    // los instrumentos no muestran números negativos.
    if (value < 0) value = 0;

    // la esquina de abajo a la izquierda del dígito que estamos dibujando. Arranca en el último.
    glm::vec2 corner(right_bottom.x - w, right_bottom.y);

    // sacamos los dígitos de derecha a izquierda. Es do while y no while para que el 0 también se dibuje.
    do {
        int digit = value % 10;   // el último dígito, el resto de dividir por 10.

        for (int s = 0; s < 7; s++) {
            // corremos los bits s lugares a la derecha y miramos el último. Si vale 1, el segmento s está prendido.
            // para saber si esta prendido usamos ese & 1
            if ((digits[digit] >> s) & 1) {
                // escalamos el segmento al tamaño del dígito y lo trasladamos a su esquina.
                add_line(corner + segments[s][0] * glm::vec2(w, h),
                         corner + segments[s][1] * glm::vec2(w, h));
            }
        }

        corner.x -= w * 1.6f;     // el dígito siguiente va a la izquierda, con un espacio entre los dos.
        value /= 10;              // sacamos el dígito que ya dibujamos.
    } while (value > 0);
}
