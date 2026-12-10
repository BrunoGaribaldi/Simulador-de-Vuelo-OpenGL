#version 460 core


layout(location = 0) in vec2 aPos; //es un vec2 porque el hud es en 2d xd

uniform mat4 uProjection; //proyección ortogonal

void main(){
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0); // z en cero porque no hay profundidad.
}