#version 460 core

in vec3 vNormal;
in vec3 vPos;


out vec4 FragColor;


//tenemos 7 uniforms que los manda Renderer y valen lo mismo para todos los fragmentos de una malla.

uniform vec3 uLightDir;     // dirección hacia el sol, en el mundo
uniform vec3 uLightColor;   // color e intensidad del sol, el Ip de la fórmula
uniform vec3 uAmbient;      // la luz ambiente, el Ia
uniform vec3 uEyePos;       // posición de la cámara, en el mundo
uniform vec3 uKd;           // color del material
uniform vec3 uKs;           // color del brillo
uniform float uShininess;   // el exponente ns, qué tan concentrado es el brillo

uniform vec3 uFogColor;         //color de la niebla.
uniform float uFogVisibility;   //distancia V en metros de la niebla.

vec3 phong(vec3 P, vec3 N){

vec3 L = normalize(uLightDir);      // hacia el sol
vec3 V = normalize(uEyePos - P);    // hacia la cámara

float NdotL = max(dot(N, L), 0.0); // producto punto normal y dirección de la luz osea del sol y max x si el sol está atras de la superficie para que no reste.

vec3 ambient = uAmbient * uKd;

vec3 diffuse = uLightColor * uKd * NdotL;

vec3 specular = vec3(0.0); //arranca en cero
if (NdotL > 0.0) { // sólo se calcula si la cara recibe sol, sino queda en cero.
    vec3 R = reflect(-L, N); // refleja respecto a la normal.
    specular = uLightColor * uKs * pow(max(dot(R, V), 0.0), uShininess); //max(dot(R, V), 0.0) si el espectador esta del otro lado de la direccion del reflejo.
}

return ambient + diffuse + specular;
}


void main()
{
    vec3 N = normalize(vNormal);

    vec3 color = phong(vPos, N);

    float d = length(vPos - uEyePos); // distancia d para neblina.
    float f = 1.0 - exp(-d/uFogVisibility);

    color = mix(color, uFogColor, f); // f=0 da color. con f = 1 da uFogColor. Al medio mezcla. 
    FragColor = vec4(color, 1.0);

    //FragColor = vec4(vNormal * 0.5 + 0.5, 1.0); Pintamos con las normales.
}