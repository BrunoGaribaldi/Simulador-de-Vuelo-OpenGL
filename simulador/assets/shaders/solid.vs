#version 460 core

layout(location = 0) in vec3 aPos; //posición en en coordenadas del objeto
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

uniform mat4 uModel;            // rotación 90 grados por ejemplo que lleva el avión a -z.
uniform mat4 uView;             // camara.
uniform mat4 uProjection;       // perspectiva.

uniform mat3 uNormalMatrix;     // la matriz de normales.
out vec3 vPos;                  // la posición del punto en el mundo.
out vec3 vNormal;

//texturas de pasto.
out vec2 vTexCoords;

void main()
{
    // 1. pasamos el punto del objeto al mundo una sola vez, y guardamos su posición para el fragment.
    //    .xyz toma las tres primeras coordenadas y descarta la w.
    vec4 world = uModel * vec4(aPos, 1.0); //avión en el mundo.
    vPos = world.xyz; //El fragment shader necesita saber dónde está cada punto en el mundo para calcular V, la dirección hacia la cámara.

    // 2. pasamos la normal al mundo con la matriz de normales, para que siga perpendicular a la superficie,
    //    y la dejamos de largo 1. Esta es la normal que va a ir al fragment para calcular la luz.
    vNormal = normalize(uNormalMatrix * aNormal);

    // mandamos el pasto
    vTexCoords = aTexCoords;

    // 3. el resto del camino, la vista y la proyección. Es la misma cuenta de antes, reusando world.
    gl_Position = uProjection * uView * world; //(PVM)
}