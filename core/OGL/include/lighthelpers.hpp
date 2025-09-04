#pragma once
#include <Light.hpp>
#include <gridMesh.hpp>
#include <sphereGeometry.hpp>
class MeshDlight : public MeshGrid{
    public:
    MeshDlight(const DirectionalLight& light);
};
class MeshPlight : public Mesh{
    public:
    MeshPlight(const PointLight& light, float size = 0.1, int lineWidth = 1);
    ~MeshPlight();
};