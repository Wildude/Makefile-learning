#include <Uniforms.hpp>
//
std::unordered_map<std::string, int>* UniformMat::getVarMap() {
    return &variableRefMap;
}
//
const UniformMat& UniformMat::operator=(const UniformMat& other){
    if(this == &other)return *this;
    type = other.type;
    varref = other.varref;
    data = other.data;
    return *this;
}
UniformMat::UniformMat(): type(""), data(4, 4), varref(0) {}
UniformMat::UniformMat(const UniformMat& other): type(other.type), data(other.data), varref(other.varref){
    
}
UniformMat::UniformMat(const std::string& datatype, const vflt& datavalue, short rows, short cols) : type(datatype), data(datavalue, rows, cols){}
UniformMat::UniformMat(const std::string& datatype, const vflt& datavalue) : type(datatype), data(datavalue){}
UniformMat::UniformMat(const std::string& dataType, const MatrixfND& dataValue) : type(dataType), data(dataValue){}

UniformMat::UniformMat(const char* datatype, const vflt& datavalue, short rows, short cols) : type(datatype), data(datavalue, rows, cols){}
UniformMat::UniformMat(const char* datatype, const vflt& datavalue) : type(datatype), data(datavalue){}

UniformMat::UniformMat(const char* dataType, const MatrixfND& dataValue) : type(dataType), data(dataValue){}
void UniformMat::setData(const MatrixfND& newData){
    data = newData;
    uploadData();
}
void UniformMat::locateVariable(GLuint programRef, const char* varName) {
    if (type == "Light"){
        std::string vname = varName;
        variableRefMap["lightType"] = glGetUniformLocation(programRef, (vname + ".lightType").c_str());
        variableRefMap["color"] = glGetUniformLocation(programRef, (vname + ".color").c_str());
        variableRefMap["direction"] = glGetUniformLocation(programRef, (vname + ".direction").c_str());
        variableRefMap["position"] = glGetUniformLocation(programRef, (vname + ".position").c_str());
        variableRefMap["attenuation"] = glGetUniformLocation(programRef, (vname + ".attenuation").c_str());
    } else if (type == "Shadow"){
        std::string vname = varName;
        variableRefMap["lightDirection"] = 
        glGetUniformLocation(programRef, (vname + ".lightDirection").c_str() );
        //
        variableRefMap["projectionMatrix"] = 
        glGetUniformLocation(programRef, (vname + ".projectionMatrix").c_str() );
        //
        variableRefMap["viewMatrix"] = 
        glGetUniformLocation(programRef, (vname + ".viewMatrix").c_str() );
        //
        variableRefMap["depthTexture"] = 
        glGetUniformLocation(programRef, (vname + ".depthTexture").c_str() );
        //
        variableRefMap["strength"] = 
        glGetUniformLocation(programRef, (vname + ".strength").c_str() );
        //
        variableRefMap["bias"] = 
        glGetUniformLocation(programRef, (vname + ".bias").c_str() );
    }
    else
    varref = glGetUniformLocation(programRef, varName);
    if (varref == -1) {
        std::cerr << "ERROR: Uniform " << varName << " not found in shader program." << std::endl;
    }
}
void UniformMat::uploadData(){
    if (varref == -1) {
        // std::cerr << "ERROR: Uniform " << varref << " doesn't exist." << std::endl;
        return;
    } 
    if(type == "vec2") {
        glUniform2f(varref, data[0][0], data[0][1]);
    } else if(type == "vec3") {
        glUniform3f(varref, data[0][0], data[0][1], data[0][2]);
    } else if(type == "vec4") {
        glUniform4f(varref, data[0][0], data[0][1], data[0][2], data[0][3]);
    } else if(type == "mat2") {
        glUniformMatrix2fv(varref, 1, GL_TRUE, &data.getFlatData()[0]);
    } else if(type == "mat3") {
        MatrixfND mat3Data(data);
        glUniformMatrix3fv(varref, 1, GL_TRUE, &data.getFlatData()[0]);
    } else if(type == "mat4") {
        MatrixfND mat4Data(data);
        glUniformMatrix4fv(varref, 1, GL_TRUE, &data.getFlatData()[0]);
    } else if(type == "sampler2D"){
        if(data.getData().size() != 1 || data[0].size() != 2) {
            std::cerr << "ERROR: sampler2D uniform must be a single[0] = double value." << std::endl;
            return;
        }
        if(data[0][0] < 0 || data[0][1] < 0) {
            std::cerr << "ERROR: sampler2D uniform value must be non-negative." << std::endl;
            return;
        }
        int texObjRef = (int)data[0][0];
        int texUnitRef = (int)data[0][1];
        // activate texture unit
        glActiveTexture(GL_TEXTURE0 + texUnitRef);
        // associate texture object reference
        // to currently active texture unit
        OGL::bindTex(texObjRef);
        // upload texture unit number [0, 15]
        // to unifrm variable in shader
        glUniform1i(varref, texUnitRef);
    } else if(type == "bool") {
        glUniform1i(varref, data[0][0] > 0 ? 1 : 0);
    } else if(type == "float"){
        glUniform1f(varref, data[0][0]);
    } else if(type == "int") {
        glUniform1i(varref, (int)data[0][0]);
    } else if(type == "Light"){
        //std::cout << " light inputting " << this << std::endl;
        //std::cout << " using map pointer: " << &variableRefMap << std::endl;
        MatrixfND lightTransform(data.subMatrix(4, 4));
        //std::cout << " accessing lightType: \n";
        glUniform1i(variableRefMap.at("lightType"), (int)data[4][0]);
        //std::cout << " accessing color: \n";
        glUniform3f(variableRefMap.at("color"), data[5][0], data[5][1], data[5][2]);

        vfND direction = lightTransform.minor(3, 3) * vfND({0, 0, -1});
        if(direction.size() != 3){
            std::invalid_argument(" light direction vector not 3D");
        }
        //std::cout << " accessing direction: \n";
        glUniform3f(variableRefMap.at("direction"), direction[0], direction[1], direction[2]);
        vfND position = lightTransform.lastCol();
        //std::cout << " accessing position: \n"; 
        glUniform3f(variableRefMap.at("position"), position[0], position[1], position[2]);
        //std::cout << " accessing attenuation: \n";
        glUniform3f(variableRefMap.at("attenuation"), data[6][0], data[6][1], data[6][2]);
        //std::cout << " light inputed\n";
    } else if (type == "Shadow"){
        // light direction vector
        glUniform3f( variableRefMap.at("lightDirection"),
        data[8][0], data[8][1], data[8][2] );
        //
        MatrixfND projectionMatrix(data.subMatrix(4, 4));
        glUniformMatrix4fv( variableRefMap.at("projectionMatrix"),
        1, true, &projectionMatrix.getFlatData()[0]);
        //
        MatrixfND viewMatrix(data.subMatrix_Ri(4));
        glUniformMatrix4fv( variableRefMap.at("viewMatrix"),
        1, true, &viewMatrix.getFlatData()[0] );
        // configure depth texture
        int textureObjectRef = (int)data[9][0];
        int textureUnitRef = 15;
        glActiveTexture( GL_TEXTURE0 + textureUnitRef );
        glBindTexture( GL_TEXTURE_2D, textureObjectRef );
        glUniform1i( variableRefMap.at("depthTexture"), textureUnitRef );
        glUniform1f( variableRefMap.at("strength"), data[9][1] );
        glUniform1f( variableRefMap.at("bias"), data[9][2] );
        }
    else {
        throw std::runtime_error("ERROR: Unsupported UniformMat type: " + type);
    }   
}
MatrixfND& UniformMat::getData(){
    return data;
}
//
template<class T>
UniformNum<T>::UniformNum(const std::string& dataType, const T& dataValue) : type(dataType), data(dataValue){}
template<class T>
UniformNum<T>::UniformNum(const char* dataType, const T& dataValue) : type(dataType), data(dataValue){}
template<class T>
void UniformNum<T>::setData(const T& newData){
    data = newData;
    uploadData();
}
template<class T>
void UniformNum<T>::locateVariable(GLuint programRef, const char* varName) {
    varref = glGetUniformLocation(programRef, varName);
    if (varref == -1) {
        std::cerr << "ERROR: UniformNum<T> " << varName << " not found in shader program." << std::endl;
    }
}
template<class T>
void UniformNum<T>::uploadData(){
    if (varref == -1) {
        //std::cerr << "ERROR: UniformNum<T> " << varref << " doesn't exist." << std::endl;
        return;
    }
    if(type == "float") {
        glUniform1f(varref, data);
    } else if(type == "int") {
        glUniform1i(varref, data);
    } else {
        throw std::runtime_error("ERROR: Unsupported uniform type: " + type);
    }
    /* (RUNTIME POLYMORPHISM OVERHEAD UNNECESSARY)
    if constexpr (is_same<T, float>::value) {
        glUniform1f(loc, data);
    } else if constexpr (is_same<T, int>::value) {
        glUniform1i(loc, data);
    } else if constexpr (is_same<T, glm::vec2>::value) {
        glUniform2fv(loc, 1, glm::value_ptr(data));
    } else if constexpr (is_same<T, glm::vec3>::value) {
        glUniform3fv(loc, 1, glm::value_ptr(data));
    } else if constexpr (is_same<T, glm::vec4>::value) {
        glUniform4fv(loc, 1, glm::value_ptr(data));
    } else {
        std::cerr << "ERROR: Unsupported uniform type." << std::endl;
    }
    */
}
template<class T>
T& UniformNum<T>::getData(){
    return data;
}