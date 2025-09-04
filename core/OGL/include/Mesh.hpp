#pragma once
#include <Geometry.hpp>
#include <Material.hpp>
class Mesh : public Object3D{
    protected:
    Geometry* geoObject;
    Material* matObject;
    // object rendered?
    bool visible;
    // reference to VAO
    GLuint vaoRef;
    bool deleter;
    public:
    //
    bool getVisible() const;
    GLuint getVAOref() const;
    Material* getMaterial();
    Geometry* getGeometry();
    const Material* getMaterial() const;
    const Geometry* getGeometry() const;
    //
    const Mesh& operator=(const Mesh& other);
    Mesh(const Mesh& other);
    Mesh();
    Mesh(Geometry* geo, Material* mat);
    Mesh(Geometry& geo, Material& mat);
    Mesh(const Geometry& geo, const Material& mat, bool unused);
    ~Mesh();
};