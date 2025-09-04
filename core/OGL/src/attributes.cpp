#include <attributes.hpp>
const Attribute& Attribute::operator=(const Attribute& other){
    if(this != &other){
        type = other.type;
        data = other.data;
        bufferRef = other.bufferRef;
    }
    return *this;
}
Attribute::Attribute(): type(""), bufferRef(0){}
Attribute::Attribute(const std::string& dataType, const std::vector<float>& data_arr) : type(dataType), data(data_arr){
    OGL::crtVBO(bufferRef);
    uploadData();
}
Attribute::Attribute(const char* dataType, const std::vector<float>& data_arr) : type(dataType), data(data_arr){
    OGL::crtVBO(bufferRef);
    uploadData();
}
Attribute::Attribute(const Attribute& other){
    *this = other;
}
// uploads data to the buffer(ref)
void Attribute::uploadData(){
    OGL::bindVBO(bufferRef);
    OGL::inputVBO(data.data(), data.size() * sizeof(float), GL_STATIC_DRAW);
}
// associates a variable in a program with this buffer
void Attribute::associate(GLuint program, const char* varName) {
    //cout << " associating: " << varName;
    int var_ref = OGL::getAttribLoc(program, varName);
    if (var_ref == -1) {
        std::cerr << "\nERROR: Attribute " << varName << " not found in shader program." << std::endl;
        return;
    }
    if(!bufferRef){
        throw std::runtime_error(" Buffer ref is NULL");
    }
    OGL::bindVBO(bufferRef);
    if(type == "int"){
        OGL::associateAttrib(var_ref, 1, GL_INT);
    } else if(type == "float") {
        OGL::associateAttrib(var_ref, 1, GL_FLOAT);
    } else if(type == "vec2") {
        OGL::associateAttrib(var_ref, 2, GL_FLOAT);
    } else if(type == "vec3") {
        OGL::associateAttrib(var_ref, 3, GL_FLOAT);
    } else if(type == "vec4") {
        OGL::associateAttrib(var_ref, 4, GL_FLOAT);
    } else {
        std::cerr << "ERROR: Unsupported attribute type: " << type << std::endl;
        return;
    }
    //cout << " success\n";
    OGL::enableAttrib(var_ref);
}
// getters and setters
std::vector<float>& Attribute::getData(){
    return data;
}
