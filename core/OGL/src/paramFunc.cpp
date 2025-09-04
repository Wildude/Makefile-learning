#include <paramFunc.hpp>
Function::Function(vflt (*funct)(float, float) ): func(funct){}
vflt Function::apply(float u, float v) const {
    return func(u, v);
}
//
Surface::Surface(vflt (*funct)(float, float) ): function(funct){}
Surface::Surface(const Function& funct) : function(funct){}
Function function;
vflt Surface::apply(float u, float v) const {
    return function.apply(u, v);
}
std::vector<std::vector<vflt>> Surface::getPoints(float uStart, float uEnd, int uResolution,
float vStart, float vEnd, int vResolution) const
{
    std::vector<std::vector<vflt>> points(uResolution + 1);
    float deltaU = (uEnd - uStart) / uResolution;
    float deltaV = (vEnd - vStart) / vResolution;
    for (int uIndex = 0; uIndex < uResolution + 1; uIndex++){
        for (int vIndex=0; vIndex < vResolution+1; vIndex++)
        {
            double u = uStart + uIndex * deltaU;
            double v = vStart + vIndex * deltaV;
            points[uIndex].push_back(apply(u,v));
        }
    }
    return points;
}
std::vector<std::vector<vflt>> Surface::getUVs(int uResolution, int vResolution) const {
    std::vector<std::vector<vflt>> uvs(uResolution+1);
    for (int uIndex = 0; uIndex < uResolution+1; uIndex++){
        for (int vIndex = 0; vIndex < vResolution+1; vIndex++){
            float u = (float)uIndex/uResolution;
            float v = (float)vIndex/vResolution;
            uvs[uIndex].push_back(vflt({u,v}));
        }
    }
    return uvs;
}
std::vector<std::vector<vflt>> Surface::getNormals(
float uStart, float uEnd, int uResolution,
float vStart, float vEnd, int vResolution) const {
    std::vector<std::vector<vflt>> normals(uResolution + 1);
    float deltaU = (uEnd - uStart) / uResolution;
    float deltaV = (vEnd - vStart) / vResolution;
    for (int uIndex = 0; uIndex < uResolution+1; uIndex++){
        for (int vIndex = 0; vIndex < vResolution+1; vIndex++){
            float u = uStart + uIndex * deltaU;
            float v = vStart + vIndex * deltaV;
            float h = 0.0001;
            vflt P0 = apply(u, v);
            vflt P1 = apply(u+h, v);
            vflt P2 = apply(u, v+h);
            normals[uIndex].push_back(vfND::calcNormal(P0, P1, P2).getData());
        }
    }
    return normals;
}
