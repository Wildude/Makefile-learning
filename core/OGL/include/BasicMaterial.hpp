#pragma once
#include <Material.hpp>
class BasicMaterial : public Material{
    public:
    BasicMaterial();
};
class PointMaterial : public BasicMaterial{
    public:
    PointMaterial();
};
class LineMaterial : public BasicMaterial{
    public:
    LineMaterial();
    LineMaterial(const std::string& lineStyle);
};
class SurfaceMaterial : public BasicMaterial{
    public:
    SurfaceMaterial();
};