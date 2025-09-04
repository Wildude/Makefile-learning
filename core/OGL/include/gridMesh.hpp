#pragma once
#include <Mesh.hpp>
#include <gridGeometry.hpp>
#include <BasicMaterial.hpp>
class MeshGrid : public Mesh{
    public:
    MeshGrid(float size = 10, int divisions = 10, 
        vflt gridColor = {0.5f, 0.5f, 0.5f}, 
        vflt centerColor = {0.8f, 0.8f, 0.8f}, int lineWidth = 3
    );
    ~MeshGrid();
};