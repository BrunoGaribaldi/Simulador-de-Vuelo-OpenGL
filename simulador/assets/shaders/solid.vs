#version 460 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

uniform mat4 uModel;            // <- la matriz de este modelo
uniform mat4 uView;             // camara.
uniform mat4 uProjection;       // perspectiva.

out vec3 vNormal;

void main()
{
    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
    vNormal = aNormal; // <- esto es la normal que va a ir al fragment para pintar.
}