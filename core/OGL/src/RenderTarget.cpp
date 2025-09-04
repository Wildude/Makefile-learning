#include <RenderTarget.hpp>
void RenderTarget::refresh(){
    OGL::bindFrameBuff(frameBufferRef);
    // configure color buffer to use this texture
    OGL::attachTex(texture.getTexRef());
    // generate a buffer to store depth information
    GLuint depthBufferRef; OGL::crtRenderBuff(depthBufferRef);
    OGL::bindRenderBuff(depthBufferRef);
    OGL::inputRenderBuff(width, height);
    OGL::attachRen(depthBufferRef);
    // check framebuffer status
    int status = OGL::checkFrameBuff();
    if(status != GL_FRAMEBUFFER_COMPLETE){
        std::cout << " FrameBuffer status error\n";
    }
}
//
const RenderTarget& RenderTarget::operator=(const RenderTarget& other){
    if(this != &other){
        width = other.width;
        height = other.height;
        frameBufferRef = other.frameBufferRef;
        texture = other.texture;
    }
    return *this;
}
//
void RenderTarget::setResolution(const std::vector<float>& resolution){
    width = resolution[0];
    height = resolution[1];
    texture.setDims((int)resolution[0], (int)resolution[1]);
    refresh();
}
const GLuint& RenderTarget::getFrameBufferRef() const {
    return frameBufferRef;
}
const int& RenderTarget::getWidth() const {
    return width;
}
const int& RenderTarget::getHeight() const {
    return height;
}
const Texture& RenderTarget::getTexture() const {
    return texture;
}
GLuint& RenderTarget::getFrameBufferRef(){
    return frameBufferRef;
}
int& RenderTarget::getWidth(){
    return width;
}
int& RenderTarget::getHeight(){
    return height;
}
Texture& RenderTarget::getTexture(){
    return texture;
}
Texture* RenderTarget::getTextureP(){
    return &texture;
}
//
RenderTarget::RenderTarget(const std::vector<float>& resolution, 
    int magFilter, 
    int minFilter, 
    int wrap
): 
width((int)resolution[0]), height((int)resolution[1]),
// generate an empty texture
texture(width, height, magFilter, minFilter, wrap) 
{
    // create and bind framebuffer
    OGL::crtFrameBuff(frameBufferRef);
    refresh();
}