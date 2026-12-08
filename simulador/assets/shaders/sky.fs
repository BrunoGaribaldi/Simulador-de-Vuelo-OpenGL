#version 460 core

in vec3 vDirection;
out vec4 FragColor;


uniform vec3 uFogColor;
layout (binding = 0) uniform samplerCube uSky;


void main(){
    //FragColor = vec4(texture(uSky, vDirection).rgb, 1.0);

    //vec3 color = texture(uSky, vDirection).rgb; //color del cielo DE DIA
    vec3 color = texture(uSky, vDirection).rgb * vec3(0.10, 0.12, 0.22); //Color del cielo de noche

    float elevation = normalize(vDirection).y; //vale 0 en el horizonte. 1 mirando derecho para arriba. negativa por debajo del horizonte.

    float f = 1.0 - smoothstep(0.0, 0.1, elevation); //smoothstep(a, b, x) vale 0 si x está por debajo de a, 1 si está por encima de b, y en el medio sube con una curva suave

    color = mix(color, uFogColor, f); 

    FragColor = vec4(color, 1.0);
}