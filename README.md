# Simulador de vuelo en OpenGL

Trabajo final de Computación Gráfica y Ambientes Virtuales, UNDEF, CRUC-IUA, 2026. Hecho por Bruno Garibaldi.

Es un simulador de vuelo en 3D escrito en C++17 con OpenGL 4.6. El avión es el SIAI-Marchetti S-211 que da la cátedra, y su movimiento lo calcula DLFDM, el modelo de vuelo de la cátedra. Hay un terreno con relieve que no se termina, un cielo con nubes, un HUD con horizonte artificial, velocidad y altitud, tres cámaras y un circuito de cinco checkpoints que hay que pasar en orden.

![El avión volando hacia el primer checkpoint](capturas/vuelo.png)

## Controles

- **Flecha arriba y flecha abajo** bajan y suben la nariz, como el bastón de un avión real.
- **Flechas izquierda y derecha** inclinan el avión hacia cada lado.
- **A y D** giran la nariz a la izquierda y a la derecha.
- **W y S** suben y bajan la potencia del motor.
- **C** cambia de cámara.
- **H** prende y apaga el HUD.
- **N** cambia entre el día y la noche.
- En la cámara orbital, arrastrar con el **botón izquierdo del mouse** gira alrededor del avión y arrastrar con el **botón derecho** acerca y aleja.

Al soltar las flechas o la A y la D, los mandos vuelven solos al centro. La potencia queda donde se la deja.

## Cámaras

Se cambian en ronda con la C. La **de atrás** sigue al avión desde atrás y un poco arriba, y es con la que arranca el programa. La **de cabina** mira desde el asiento de adelante. La **orbital** gira libremente alrededor del avión con el mouse.

## El circuito

Son cinco cubos que se pasan en orden, y el primero está derecho adelante. El próximo se ve amarillo, los que faltan grises y los que ya se pasaron verdes. Un checkpoint cuenta cuando el avión pasa a menos de 150 m de su centro.

## Mejoras gráficas

- **Antialiasing por multisampling (MSAA)** con 8 muestras por píxel, que suaviza los bordes dentados.
- **Niebla** del color del horizonte, que funde el terreno lejano con el cielo.
- **Reflejo del cielo** en el vidrio dorado de la cabina.
- **Día y noche**, que se cambian con la N.
- **Luces en las puntas de las alas**, roja a la izquierda y verde a la derecha, que titilan e iluminan el avión. Se notan más de noche.

Además el terreno se repite alrededor del avión para que nunca se termine.

## Dependencias

Hace falta Linux con una placa de video compatible con OpenGL 4.6, g++ con soporte de C++17, make, GLFW 3 y GLM. En Ubuntu se instalan con este comando.

```sh
sudo apt install build-essential libglfw3-dev libglm-dev
```

GLAD 2, stb_image y DLFDM ya vienen en `simulador/third_party`, así que no hay que instalarlas.

## Compilar y ejecutar

```sh
cd simulador
make
make run
```

`make` compila, `make run` compila si hace falta y abre el simulador, y `make clean` borra lo compilado. El programa busca sus archivos en la carpeta `assets`, así que hay que ejecutarlo desde `simulador`, que es lo que hace `make run`.
