#pragma once
#include <OGL_namespace.hpp>
class Attribute {
    std::string type;
    std::vector<float> data;
    GLuint bufferRef;
    //int* result;
    public:
    const Attribute& operator=(const Attribute&); 
    Attribute();
    Attribute(const Attribute& other);
    Attribute(const std::string&, const std::vector<float>&);
    Attribute(const char*, const std::vector<float>&);
    void uploadData();    // associates a variable in a program with this buffer
    void associate(GLuint, const char*);    // getters and setters
    std::vector<float>& getData();
};