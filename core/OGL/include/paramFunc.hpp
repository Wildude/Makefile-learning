#pragma once
#include <vectorfND.hpp>
struct Function{
    Function(vflt (*funct)(float, float) = NULL);
    vflt apply(float u, float v) const;
    vflt (*func) (float, float);
};
struct Surface{
    Surface(vflt (*funct)(float, float) = NULL);
    Surface(const Function& funct) ;
    Function function;
    virtual vflt apply(float u, float v) const;
    std::vector<std::vector<vflt>> getPoints(float uStart, float uEnd, int uResolution,
    float vStart, float vEnd, int vResolution) const;
    std::vector<std::vector<vflt>> getUVs(int uResolution, int vResolution) const;
    std::vector<std::vector<vflt>> getNormals(
    float uStart, float uEnd, int uResolution,
    float vStart, float vEnd, int vResolution) const;
};