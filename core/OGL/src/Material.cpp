#include <Material.hpp>
bool Material::checkUniforms(const std::string& key) {
    // cout << "checking uniform: " << key << endl;
    return (uniforms.find(key) != uniforms.end());
}
UniformMat& Material::getUniforms(const std::string& key){
    /*
    try {
        // std::cout << " getting uniform: " << key << std::endl;
        
    }
    */
    return uniforms.at(key);
    /*
    catch(const std::out_of_range& excep){
        std::cout << " key: " << key << "not found: " << excep.what() << std::endl;
    }
    */
}
const UniformMat& Material::getUniforms(const std::string& key) const {
    /*
    try {
        
    }
    catch(const std::out_of_range& excep){
        // cout << " key: " << key << "not found: " << excep.what() << endl;
    }
    */
    return uniforms.at(key);
}
std::unordered_map<std::string, UniformMat>& Material::getUniforms(){
    return uniforms;
}
std::unordered_map<std::string, RenderSetting>& Material::getRenderSettings(){
    return renderSettings;
}
const RenderSetting& Material::getRenderSettings(const std::string& key) const {
    return renderSettings.at(key);
}
RenderSetting& Material::getRenderSettings(const std::string& key){
    return renderSettings.at(key);
}
//
GLuint Material::getProgramRef() const {
    return programRef;
}
int Material::getDrawStyle() const {
    return drawStyle;
}
Material::Material(): programRef(0), drawStyle(-1) {}
//
Material::Material(const char* vertexShaderFile, 
const char* fragmentShaderFile): 
programRef(OGL::createShaderFromPath(vertexShaderFile, fragmentShaderFile)),
drawStyle(GL_TRIANGLES){
    std::cout << " creating material:\n";
    addUniform("mat4", "modelMatrix", Matf::IdentityND(4));
    addUniform("mat4", "projectionMatrix", Matf::IdentityND(4));
    addUniform("mat4", "viewMatrix", Matf::IdentityND(4));
}
Material::Material(const Material& other){
    programRef = other.programRef;
    drawStyle = other.drawStyle;
    uniforms = other.uniforms;
    renderSettings = other.renderSettings;
}
void Material::locateUniforms(){
    for(auto& pair: uniforms){
        pair.second.locateVariable(programRef, pair.first.c_str());
    }
}
void Material::addUniform(const std::string& type, const std::string& variableName, const MatrixfND& mat){
    uniforms[variableName] = UniformMat(type, mat);
    if(type == "Light"){
        // cout << " UNIFORM_MAP: " << &uniforms << endl;
        // cout << " adding light(" << variableName 
        // << ") uniform with address: " 
        // << &uniforms.at(variableName);
        // getting uniforms
        // cout << (&uniforms.at(variableName) == &getUniforms(variableName) ? " true" : " false") << endl;
    }
}
void Material::addRenderSetting(const std::string& name, int value){
    renderSettings[name] = RenderSetting(name, value);
}
DepthMaterial::DepthMaterial(): Material("../core/OGL/shaders/vertex/DepthMaterial.vert",
"../core/OGL/shaders/fragment/DepthMaterial.frag"){}