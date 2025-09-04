#pragma once
#include <Object3D.hpp>
#include <unordered_map>
#include <attributes.hpp>
class Geometry : public Object3D{
    std::unordered_map<std::string, Attribute> attributes;
    short vertexCount;
    public:
    //
    const std::unordered_map<std::string, Attribute>& getAttributes() const;
    std::unordered_map<std::string, Attribute>& getAttributes();
    short getVertexCount() const;
    //
    Geometry(short vcount = -1);
    void addAttribute(const std::string& type, 
    const std::string& variable, const std::vector<float>& data);
    void applyMatrix(const MatrixfND& matrix, bool local) override;
    virtual ~Geometry();
};