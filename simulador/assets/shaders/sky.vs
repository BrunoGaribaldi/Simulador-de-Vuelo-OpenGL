#version 460 core

layout(location = 0) in vec3 aPos; // los vertices del cubo

uniform mat4 uView;             // camara.
uniform mat4 uProjection;       // perspectiva.

out vec3 vDirection;

void main(){

    vDirection = aPos;
    vec4 pos = uProjection * uView * vec4(aPos, 1.0);
    gl_Position = pos.xyww;
}