#include "graficos/texture.h"
#include <glad/gl.h>
#include <cmath>

Texture::~Texture(){
    glDeleteTextures(1, &id_);
}

void Texture::load_cubemap(const std::vector<ImageData>& faces){

    // le decimos en el primer parámetro que no es una textura común, que es un cubemap
    glCreateTextures(GL_TEXTURE_CUBE_MAP , 1, &id_);                                  // 1. crear

    int niveles = 1;
    glTextureStorage2D(id_ , niveles , GL_RGBA8 ,faces[0].width, faces[0].height);    // 2. reservar

    for (int face=0 ; face<6 ; face++){
        glTextureSubImage3D(id_, 0, 0, 0, face, faces[face].width, 
            faces[face].height, 1, GL_RGBA, GL_UNSIGNED_BYTE, faces[face].pixels.data()); //3. Cargamos las imágenes en la gpu.
    }
   
    // 4. parametrizar. Los filtros en GL_LINEAR mezclan los píxeles vecinos en vez de mostrarlos como cuadraditos.
    // No usamos un filtro con mipmap porque reservamos un solo nivel.
    glTextureParameteri(id_, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(id_, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // en los bordes de cada cara no se mezcla con el lado opuesto de la imagen, así no se ven las uniones.
    // Un cubemap tiene tres coordenadas, por eso va también la R.
    glTextureParameteri(id_, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(id_, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(id_, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

}

void Texture::load_2d(const ImageData& image){

    glCreateTextures(GL_TEXTURE_2D , 1, &id_); //1. Creamos. Cambiamos la macro respecto de el cubemap, ahora es un 2d.

    //calculamos la cantidad de niveles del mipmap
    int levels = (int)std::log2((float)image.width) + 1;

    glTextureStorage2D(id_, levels, GL_RGBA8, image.width, image.height); //2. Reservar.

    glTextureSubImage2D(id_, 0, 0, 0, image.width, image.height, 
        GL_RGBA, GL_UNSIGNED_BYTE, image.pixels.data()); // 3. Cargamos

    glGenerateTextureMipmap(id_);

    // 4. parametrizar. Para achicar usamos los mipmaps. Promedia dentro de un nivel y también entre los dos niveles
    // más cercanos, así de lejos no aparecen patrones raros. Para agrandar alcanza con mezclar los 4 vecinos.
    //glTextureParameteri(id_, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //glTextureParameteri(id_, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(id_, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTextureParameteri(id_, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // el pasto se repite sobre el terreno, así que fuera de [0, 1] la textura vuelve a empezar.
    // Es una textura 2D, así que solo tiene S y T.
    glTextureParameteri(id_, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(id_, GL_TEXTURE_WRAP_T, GL_REPEAT);

}