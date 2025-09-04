#pragma once
#include <OGL_namespace.hpp>
#include <MatrixfND.hpp>
#include <unordered_map>
class UniformMat{
    protected:
    std::string type;
    MatrixfND data;
    int varref;
    // reference for multiple variable locations in program
    std::unordered_map<std::string, int> variableRefMap;

    //int* result;
    public:
    //
    std::unordered_map<std::string, int>* getVarMap();
    //
    const UniformMat& operator=(const UniformMat& other);
    UniformMat();
    UniformMat(const UniformMat& other);
    UniformMat(const std::string& datatype, const vflt& datavalue, short rows, short cols) ;
    UniformMat(const std::string& datatype, const vflt& datavalue) ;
    UniformMat(const std::string& dataType, const MatrixfND& dataValue) ;
    
    UniformMat(const char* datatype, const vflt& datavalue, short rows, short cols) ;
    UniformMat(const char* datatype, const vflt& datavalue) ;

    UniformMat(const char* dataType, const MatrixfND& dataValue) ;
    void setData(const MatrixfND& newData);
    void locateVariable(GLuint programRef, const char* varName);
    void uploadData();
    MatrixfND& getData();
};
template <class T>
class UniformNum{
    std::string type;
    T data;
    int varref;
    //int* result;
    public:
    UniformNum(const std::string& dataType, const T& dataValue) ;
    UniformNum(const char* dataType, const T& dataValue) ;
    void setData(const T& newData);
    void locateVariable(GLuint programRef, const char* varName);
    void uploadData();
    T& getData();
};