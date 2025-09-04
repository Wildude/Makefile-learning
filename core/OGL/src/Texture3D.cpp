// for texture processing
#define STB_IMAGE_IMPLEMENTATION
#include <glad/stb_image.h>
//
#include <Texture3D.hpp>
/*
GLuint textureRef,
    magFilter, minFilter, wrap;
    int width, height;
    unsigned char* pixelData;
*/
Texture::Texture(const char* filename): 
magFilter(GL_LINEAR), minFilter(GL_LINEAR_MIPMAP_LINEAR), wrap(GL_REPEAT)
{
    // create width, height and component buffers (int)
    int /*widthBuf, heightBuf,*/
    compBuf;
    // last argument as 4: generates RGBA formatted buffer
    stbi_set_flip_vertically_on_load(true);
    pixelData = stbi_load(filename, &width, &height, &compBuf, 4);
    uploadData();
}
// generate an empty texture - used by RenderTarget class
Texture::Texture(int w, int h, 
    int magFil = GL_LINEAR, 
    int minFil = GL_LINEAR, 
    int wrp = GL_CLAMP_TO_EDGE
):
    magFilter(magFil), minFilter(minFil), wrap(wrp),
    width(w), height(h),
    pixelData(NULL)
{
    uploadData();
}
void Texture::refresh(){
    // specify texture used by the following functions
    OGL::bindTex(textureRef);
    // send pixel data to texture buffer
    if(pixelData){
        OGL::inputTex(pixelData, width, height);
    } else{
        OGL::inputTex(NULL, width, height);
    }
    // generate mipmap image from the uploaded pixel data
    OGL::crtMipMap();
    // specify technique for magnifying/minifying textures
    OGL::texParams(GL_TEXTURE_MAG_FILTER, magFilter);
    OGL::texParams(GL_TEXTURE_MIN_FILTER, minFilter);
    // specify how texture is wrapped 
    // (what happens to textre coordinates outside range [0, 1]
    OGL::texParams(GL_TEXTURE_WRAP_S, wrap);
    OGL::texParams(GL_TEXTURE_WRAP_T, wrap);
    // set default border color to white (important for rendering shadows)
    // vflt borderColor = {1.0f, 1.0f, 1.0f, 1.0f};
}
//
const Texture& Texture::operator=(const Texture& other){
    if(this == &other)return *this;
    textureRef = other.textureRef;
    minFilter = other.minFilter;
    magFilter = other.magFilter;
    height = other.height;
    width = other.width;
    if(pixelData)delete pixelData;
    pixelData = other.pixelData;
    return *this;
}
GLuint Texture::getTexRef() const { 
    return textureRef;
}
void Texture::setDims(int wid, int hei){
    width = wid;
    height = hei;
    refresh();
}
// upload pixel data to GPU
void Texture::uploadData(){
    OGL::crtTex(textureRef);
    refresh();
}