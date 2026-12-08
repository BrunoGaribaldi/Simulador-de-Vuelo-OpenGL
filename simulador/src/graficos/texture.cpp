#include "graficos/texture.h"
#include <glad/gl.h>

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