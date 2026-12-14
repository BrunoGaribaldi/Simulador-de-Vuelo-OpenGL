#version 460 core

in vec3 vNormal;
in vec3 vPos;
in vec2 vTexCoords;

out vec4 FragColor;

// este shader lo usamos para dibujar el avión, el terreno, los cubos.
// el tema es que solo el terreno necesita la textura de pasto.
// esto me dice 1 para terreno, 0 para lo demas.
uniform float uUseTexture; 
layout (binding = 1) uniform sampler2D uTexture; // va en la 1 porque la 0 pusimos el skybox.

uniform float uReflect; // cuanto refleja la malla. Vidrio del avión.
layout (binding = 0) uniform samplerCube uSky; //necesitamos el cubemap del cielo para reflejarlo en la cabina.

uniform vec3 uSkyTint;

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

// luces de las alas. Son luces puntuales, así que de cada una hace falta la posición y el color.
// cuando están apagadas el color llega en (0,0,0) y no suman nada.
uniform vec3 uLeftLightPos;
uniform vec3 uLeftLightColor;
uniform vec3 uRightLightPos;
uniform vec3 uRightLightColor;

//kd para decidir si usamos el color o la textura.
vec3 phong(vec3 P, vec3 N, vec3 kd){

    vec3 L = normalize(uLightDir);      // hacia el sol
    vec3 V = normalize(uEyePos - P);    // hacia la cámara

    float NdotL = max(dot(N, L), 0.0); // producto punto normal y dirección de la luz osea del sol y max x si el sol está atras de la superficie para que no reste.

    vec3 ambient = uAmbient * kd;

    vec3 diffuse = uLightColor * kd * NdotL;

    vec3 specular = vec3(0.0); //arranca en cero
    if (NdotL > 0.0) { // sólo se calcula si la cara recibe sol, sino queda en cero.
        vec3 R = reflect(-L, N); // refleja respecto a la normal.
        specular = uLightColor * uKs * pow(max(dot(R, V), 0.0), uShininess); //max(dot(R, V), 0.0) si el espectador esta del otro lado de la direccion del reflejo.
    }

    return ambient + diffuse + specular;
}

// luces de las alas. Es el mismo phong pero para una luz puntual.
// No suma la luz ambiente, porque es una sola para toda la escena y ya la sumó phong().
vec3 phong_point(vec3 P, vec3 N, vec3 kd, vec3 lightPos, vec3 lightColor){

    vec3 L = normalize(lightPos - P);   // hacia la luz. Ahora cambia en cada punto.
    vec3 V = normalize(uEyePos - P);    // hacia la cámara

    // la atenuación. Cuanto más lejos está la luz, menos ilumina.
    float dL = length(lightPos - P);
    float fatt = min(1.0 / (1.0 + 0.2 * dL + 0.5 * dL * dL), 1.0);

    float NdotL = max(dot(N, L), 0.0);

    vec3 diffuse = lightColor * kd * NdotL;

    vec3 specular = vec3(0.0);
    if (NdotL > 0.0) {
        vec3 R = reflect(-L, N);
        specular = lightColor * uKs * pow(max(dot(R, V), 0.0), uShininess);
    }

    return fatt * (diffuse + specular);
}

vec3 cabina (vec3 R){ // en la cabina reflejamos cielo, niebla y pasto.

    float elevation = normalize(R).y;

    if (elevation >= 0.0){ // el cielo
        vec3 sky = texture(uSky, R).rgb * uSkyTint;
        float f_horizon = 1.0 - smoothstep(0.0, 0.1, elevation);   // 1 en el horizonte, 0 a partir de 0,1
        sky = mix(sky, uFogColor, f_horizon);
        return sky;

    }else{ // el pasto
        vec3 grass = textureLod(uTexture, vec2(0.5, 0.5), 8.0).rgb; // me permite elegir el nivel de mipmap. elijo el ultimo el 1x1. Las coords dan igual
        vec3 L = normalize(uLightDir);
        float NdotL = max(dot(vec3(0.0, 1.0, 0.0), L), 0.0); // armo una normal del pasto como 0,1,0. NO es la real del pasto, es simulada. Producto punto con el sol.
        grass = grass * (uAmbient + uLightColor * NdotL); // hacemos un mini phong sin la componente especular.
        float f_horizon = 1.0 - smoothstep(0.0, 0.1, -elevation); //smoothstep(0.0, 0.1, x) funciona para x entre 0 y 1. En el piso, la y del reflejo es negativa. La damos vuelta.
        grass = mix(grass, uFogColor, f_horizon);

        return grass;
    }
}


void main()
{
    vec3 kd = uKd;
    if (uUseTexture > 0.5){ // comparamos por 0.5 para evitar errores de redondeo. En teoría es 0 o 1.
        kd = texture(uTexture, vTexCoords).rgb;
    }

    vec3 N = normalize(vNormal);

    vec3 color = phong(vPos, N, kd);

    // luces de las alas. Se suman a lo que ya daba el sol.
    color = color + phong_point(vPos, N, kd, uLeftLightPos, uLeftLightColor);
    color = color + phong_point(vPos, N, kd, uRightLightPos, uRightLightColor);

    vec3 V = normalize(uEyePos - vPos);
    vec3 R = reflect(-V, N);

    if (uReflect>0){
        color = mix(color, cabina(R), uReflect);
    }


    // la niebla se calcula despues de phong porque no se ilumina.
    // si la calculamos antes de phong tendriamos sombras, se vería mas oscuro donde no da el sol. NO tiene sentido.
    float d = length(vPos - uEyePos); // distancia d para neblina.
    //float exponente = (d/uFogVisibility) * (d/uFogVisibility); //niebla cuadrática
    float exponente = (d/uFogVisibility);
    float f = 1.0 - exp(-exponente); 
    color = mix(color, uFogColor, f); // f=0 da color. con f = 1 da uFogColor. Al medio mezcla. 
    FragColor = vec4(color, 1.0);

    //FragColor = vec4(vNormal * 0.5 + 0.5, 1.0); //Pintamos con las normales.
}