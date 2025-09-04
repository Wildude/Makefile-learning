#include <OGL_namespace.hpp>
int OGL::setAttribute(SDL_GLattr attr, int value) {
    return SDL_GL_SetAttribute(attr, value);
}
int OGL::getAttribute(SDL_GLattr attr, int* value) {
    return SDL_GL_GetAttribute(attr, value);
}
SDL_GLContext OGL::crtContext(SDL_Window* window) {
    return SDL_GL_CreateContext(window);
}
int OGL::initGlad() {
    return gladLoadGLLoader(SDL_GL_GetProcAddress);
}
void* OGL::loadFunc(const char* name) {
    return SDL_GL_GetProcAddress(name);
}
void OGL::deleteContext(const SDL_GLContext& context) {
    SDL_GL_DeleteContext(context);
}
const char* OGL::getInfo(GLenum info){
    return (const char*)glGetString(info);
}
const char* OGL::getInfo(){
    std::string result;
    result += " info: \n";
    result += " version: " + std::string(OGL::getInfo(GL_VERSION)) + "\n";
    result += " vendor: " + std::string(OGL::getInfo(GL_VENDOR)) + "\n";
    result += " renderer: " + std::string(OGL::getInfo(GL_RENDERER)) + "\n";
    result += " shader: " + std::string(OGL::getInfo(GL_SHADING_LANGUAGE_VERSION)) + "\n";
    return result.c_str();
}
const char* OGL::getVersion() {
    return (const char*)glGetString(GL_VERSION);
}
const char* OGL::getVendor() {
    return (const char*)glGetString(GL_VENDOR);
}
const char* OGL::getRenderer() {
    return (const char*)glGetString(GL_RENDERER);
}
const char* OGL::getShaderVersion() {
    return (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
}
void OGL::enable(GLenum setting){
    glEnable(setting);
}
void OGL::disable(GLenum setting){
    glDisable(setting);
}
// Compile a shader and return its ID
GLuint OGL::compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    // Check compilation status
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::string errmsg = "ERROR: " + std::string(type == GL_FRAGMENT_SHADER ? "fragment" : "vertex") + " Shader compilation failed ("  + source + ")\n" + infoLog;
        glDeleteShader(shader); // delete shader if compilation failed
        throw std::runtime_error(errmsg);
        shader = 0; // return 0 to indicate failure
    }
    return shader;
}
// Link vertex and fragment shaders into a program
GLuint OGL::createShaderProgram(const char* vertexShaderSource, const char* fragmentShaderSource) {
     std::cout << " creating shader program: \n";
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    if (vertexShader == 0 || fragmentShader == 0) return 0;

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // Check link status
    GLint success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "ERROR: Shader linking failed\n" << infoLog << std::endl;
        return 0;
    }
    // shaders can be deleted after linking
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    // std::cout << " success\n";
    return shaderProgram;
}
GLuint OGL::createShaderFromPath(const char* vertexPath, const char* fragmentPath){
    std::cout << " creating shader from path\n";
    return createShaderProgram(read_file(vertexPath).c_str(), read_file(fragmentPath).c_str());
}
void OGL::deleteShader(GLuint shaderRef){
    glDeleteShader(shaderRef);
}
void OGL::deleteProgram(GLuint programRef){
    glDeleteProgram(programRef);
}
// functions regarding vertex array objects (VAO)   
void OGL::crtVAO(GLuint& vao, int count ) {
    glGenVertexArrays(count, &vao);
}
void OGL::bindVAO(GLuint vao) {
    glBindVertexArray(vao);
}
void OGL::deleteVAO(GLuint& vao) {
    glDeleteVertexArrays(1, &vao);
}
// functions regarding vertex buffer objects (VBO)

// creates a Vertex buffer object (VBO)
void OGL::crtVBO(GLuint& vbo, int count ) {
    glGenBuffers(count, &vbo);
}
// binds a vertex buffer object (VBO) to the currently bound vertex array object (VAO)
void OGL::bindVBO(GLuint vbo, GLenum target ) {
    glBindBuffer(target, vbo);
}
// same as glBufferData but with a pointer to data
void OGL::inputVBO(const void* data, GLsizeiptr size, 
    GLenum usage, GLenum target ) {
    glBufferData(target, size, data, usage);
}
// deletes the vertex buffer
void OGL::deleteVBO(GLuint& vbo) {
    glDeleteBuffers(1, &vbo);
}
// functions regarding vertex attributes

// gets the reference to the variable in a shader program
GLuint OGL::getAttribLoc(GLuint program, const char* name) {
    return glGetAttribLocation(program, name);
}
// associates the currently bound VBO to an attribute variable referenced by var_ref
void OGL::associateAttrib(GLuint var_ref, GLint size, 
    GLenum type, GLboolean normalized , GLsizei stride , const void* pointer ) {
    glVertexAttribPointer(var_ref, size, type, normalized, stride, pointer);
}
/* specfies that the attribute variable referenced by var_ref is enabled 
*  (data will be streamed from the VBO to it)
*/ 
void OGL::enableAttrib(GLuint var_ref) {
    glEnableVertexAttribArray(var_ref);
}
// size of primitives and such
void OGL::setPointSize(GLfloat size) {
    glPointSize(size);
}
void OGL::setLineWidth(GLfloat width) {
    glLineWidth(width);
}
// texture related functions:
// create a texture buffer
void OGL::crtTex(GLuint& texref, int texcount ){
    glGenTextures(texcount, &texref);
}
// binds a texture buffer to some bind target
void OGL::bindTex(GLuint texref, GLenum bindTarget ){
    glBindTexture(bindTarget, texref);
}
// loads data into the texture buffer
void OGL::inputTex(const void* pixelData, int width, int height, 
    GLenum format , GLint internalFormat , 
    GLenum target , GLint border ,  GLint level , GLenum type ){
    // the function:
    glTexImage2D(target, level, internalFormat, width, height, border, format, type, pixelData);
}
// creates mipmap for the current bindtarget (the texture bound to the bindtarget)
void OGL::crtMipMap(GLenum target ){
    glGenerateMipmap(target);
}
// sets the texture parameter values for various parameters
// like GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER, etc.
// to GL_NEAREST, GL_LINEAR, GL_NEAREST_MIPMAP_NEAREST, etc.
void OGL::texParams(GLenum pName, GLint pValue, GLenum target ){
    glTexParameteri(target, pName, pValue);
}
// framebuffer related functions:
// create a framebuffer
void OGL::crtFrameBuff(GLuint& ref, int buffcount ){
    glGenFramebuffers(buffcount, &ref);
}
// bind a framebuffer
void OGL::bindFrameBuff(GLuint ref, GLenum target ){
    glBindFramebuffer(target, ref);
}
// attach a texture to the framebuffer
void OGL::attachTex(GLuint texref, GLenum attachment , GLenum target , GLuint level ){
    glFramebufferTexture(target, attachment, texref, level);
}
// checks correct configuration of renderbuffers
int OGL::checkFrameBuff(GLenum target ){
    return glCheckFramebufferStatus(target);
}
//  renderbuffer related functions:
// creates a renderbuffer
void OGL::crtRenderBuff(GLuint& ref, int buffcount ){
    glGenRenderbuffers(buffcount, &ref);
}
// binds a renderbuffer
void OGL::bindRenderBuff(GLuint ref, GLenum target ){
    glBindRenderbuffer(target, ref);
}
// stores data in a renderbuffer
void OGL::inputRenderBuff(int width, int height, GLenum format , GLenum target ){
    glRenderbufferStorage(target, format, width, height);
}
// attaches a renderbuffer to the framebuffer
void OGL::attachRen(GLuint renBuffRef, GLenum attachment , 
GLenum frameBuffTarget , GLenum renBuffTarget ){
    glFramebufferRenderbuffer(frameBuffTarget, attachment, renBuffTarget, renBuffRef);
}

/*
*
* 
* 
* 
* 
*/
/*
    SDL_Window* window;
    std::string title;
    int x, y, w, h,
    majorversion, 
    minorversion,
    profile;
    Uint32 flag;
    float col[4];
    SDL_GLContext context;
*/
SDL_Window* OGL::WINDOW::getwin() const
{
    return window;
}
OGL::WINDOW::~WINDOW()
{
    SDL_DestroyWindow(window);
    OGL::deleteContext(context);
}
void OGL::WINDOW::setVersion(){
    setAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, majorversion);
    setAttribute(SDL_GL_CONTEXT_MINOR_VERSION, minorversion);
    setAttribute(SDL_GL_CONTEXT_PROFILE_MASK, profile);
}
void OGL::WINDOW::addversion(std::string& str){
    str = "#version " + std::to_string(majorversion) + std::to_string(minorversion) + "0 " + 
    (profile == SDL_GL_CONTEXT_PROFILE_CORE ? " core" : " compatibility") + "\n" + str;   
}
OGL::WINDOW::WINDOW(): title(""), 
x(SDL_WINDOWPOS_CENTERED), y(SDL_WINDOWPOS_CENTERED), w(640), h(480), 
majorversion(3), minorversion(3), profile(SDL_GL_CONTEXT_PROFILE_CORE),
flag(SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL),
col{0, 0, 0, 0}
{
    INIT();
}
OGL::WINDOW::WINDOW(const char* title_): WINDOW(title_, 3, 3, SDL_GL_CONTEXT_PROFILE_CORE){}
OGL::WINDOW::WINDOW(const char* title_, int major, int minor, int prof): WINDOW(){
    title = title_;
    majorversion = major;
    minorversion = minor;
    profile = prof;
}
OGL::WINDOW::WINDOW(const char* title_, Uint32 flag_): WINDOW(title_){
    flag = flag_ | SDL_WINDOW_OPENGL;
}
OGL::WINDOW::WINDOW(const char* title_, int w_, int h_): WINDOW(title_){
    w = w_; h = h_;
}
OGL::WINDOW::WINDOW(const char* title_, int x_, int y_, int w_, int h_, Uint32 flag_) :
title(title_), x(x_), y(y_), w(w_), h(h_), flag(flag_), col{0, 0, 0, 0}
{
    INIT();
    flag = SDL_WINDOW_OPENGL | flag;
}
int OGL::WINDOW::getx() const {return x;}
int OGL::WINDOW::gety() const {return y;}
int OGL::WINDOW::getw() const {return w;}
int OGL::WINDOW::geth() const {return h;}
const std::string& OGL::WINDOW::gettitle() {return title;}
void OGL::WINDOW::setRGB(const SDL_Color& col){
    setRGB(col.r, col.g, col.b, col.a);
}
void OGL::WINDOW::setRGB(Uint8 r , Uint8 g , Uint8 b , Uint8 a )
{
    col[0] = (float)r/255.0f;
    col[1] = (float)g/255.0f;
    col[2] = (float)b/255.0f;
    col[3] = (float)a/255.0f;
}
void OGL::WINDOW::setCol(float r , float g , float b , float a ){
    col[0] = r; col[1] = g; col[2] = b; col[3] = a;
}
int OGL::WINDOW::INIT()
{
    return (SDL_WasInit(SDL_INIT_VIDEO) ? SDL_WasInit(SDL_INIT_VIDEO) : SDL_Init(SDL_INIT_VIDEO));
}
void OGL::WINDOW::setwin(const char* title_ , int x_ , 
    int y_ , int w_ , int h_ , Uint32 flag_ )
{
    title = title_;
    x = x_;
    y = y_;
    w = w_;
    h = h_;
    flag = flag_;
}
int OGL::WINDOW::crt()
{
    setVersion();
    crtwin();
    if(!window)return -1;
    context = crtContext(window);
    if(!context)return -2;
    else return 1;
}
SDL_Window* OGL::WINDOW::crtwin()
{
    window = SDL_CreateWindow(title.c_str(), x, y, w, h, flag);
    return window;
}
void OGL::WINDOW::setdim(int w_ , int h_ )
{
    w = w_; h = h_;
}
void OGL::WINDOW::setpos(int x_ , int y_ )
{
    x = x_; y = y_;
}
void OGL::WINDOW::setflag(Uint32 flag_ )
{
    flag = flag_ | SDL_WINDOW_OPENGL;
}
 void OGL::WINDOW::clrDepth(){
    clr(GL_DEPTH_BUFFER_BIT);
}
void OGL::WINDOW::clr(GLenum buffer ){
    glClearColor(col[0], col[1], col[2], col[3]);
    glClear(GL_COLOR_BUFFER_BIT | buffer);
    //SDL_GL_SwapWindow(window);
}