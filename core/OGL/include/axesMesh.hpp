#pragma once
#include <axesGeometry.hpp>
#include <Mesh.hpp>
#include <BasicMaterial.hpp>
class MeshAxes : public Mesh{
    public:
    MeshAxes(float, int);
    ~MeshAxes();
};