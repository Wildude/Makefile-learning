#include <surfaceGeometry.hpp>
#include <Basic.hpp>
GeoSurface::GeoSurface(const Surface& surface, float uStart, float uEnd, int uResolution,
float vStart, float vEnd, int vResolution):Geometry(uResolution * vResolution * 6){
    std::vector<std::vector<vflt>> points = surface.getPoints(uStart, uEnd, uResolution, vStart, vEnd, vResolution);
    std::vector<std::vector<vflt>> uvs = surface.getUVs(uResolution, vResolution);
    std::vector<std::vector<vflt>> vertexNormals = surface.getNormals(uStart, uEnd, uResolution, vStart, vEnd, vResolution);
    std::vector<vflt> quadColors = {
        vflt({1, 0, 0}), vflt({0, 1, 0}),
        vflt({0, 0, 1}), vflt({0, 1, 1}),
        vflt({1, 0, 1}), vflt({1, 1, 0})
    };
    std::vector<vflt> positionList;
    std::vector<vflt> colorList;
    std::vector<vflt> uvList;
    std::vector<vflt> vertexNormalList;
    std::vector<vflt> faceNormalList;
    for (int uIndex=0; uIndex<uResolution; uIndex++)
    {
        for (int vIndex=0; vIndex<vResolution; vIndex++)
        {
            // position coordinates
            vflt pA = points[uIndex+0][vIndex+0];
            vflt pB = points[uIndex+1][vIndex+0];
            vflt pD = points[uIndex+0][vIndex+1];
            vflt pC = points[uIndex+1][vIndex+1];
            //
            positionList.push_back(pA);
            positionList.push_back(pB);
            positionList.push_back(pC);
            positionList.push_back(pA);
            positionList.push_back(pC);
            positionList.push_back(pD);
            // colors
            for(const vflt& color : quadColors)
            colorList.push_back(color);
            vflt uvA = uvs[uIndex + 0][vIndex + 0],
            uvB = uvs[uIndex + 1][vIndex + 0],
            uvD = uvs[uIndex + 0][vIndex + 1],
            uvC = uvs[uIndex + 1][vIndex + 1];
            //
            uvList.push_back(uvA);
            uvList.push_back(uvB);
            uvList.push_back(uvC);
            uvList.push_back(uvA);
            uvList.push_back(uvC);
            uvList.push_back(uvD);
            // vertex normal vectors
            vflt nA = vertexNormals[uIndex+0][vIndex+0];
            vflt nB = vertexNormals[uIndex+1][vIndex+0];
            vflt nD = vertexNormals[uIndex+0][vIndex+1];
            vflt nC = vertexNormals[uIndex+1][vIndex+1];
            //
            vertexNormalList.push_back(nA);
            vertexNormalList.push_back(nB);
            vertexNormalList.push_back(nC);
            vertexNormalList.push_back(nA);
            vertexNormalList.push_back(nC);
            vertexNormalList.push_back(nD);
            // face normal vectors
            vflt fn0 = vfND::calcNormal(pA, pB, pC).getData();
            vflt fn1 = vfND::calcNormal(pA, pC, pD).getData();
            //
            faceNormalList.push_back(fn0);
            faceNormalList.push_back(fn0);
            faceNormalList.push_back(fn0);
            faceNormalList.push_back(fn1);
            faceNormalList.push_back(fn1);
            faceNormalList.push_back(fn1);
            //
        }
    }
    vflt positionData = flatten<float>(positionList);
    vflt colorData = flatten<float>(colorList);
    vflt uvData = flatten<float>(uvList);
    vflt vertexNormalData = flatten<float>(vertexNormalList);
    vflt faceNormalData = flatten<float>(faceNormalList);
    //
    addAttribute("vec3", "vertexPosition", positionData);
    addAttribute("vec3", "vertexColor", colorData);
    addAttribute("vec2", "vertexUV", uvData);
    addAttribute("vec3", "vertexNormal", vertexNormalData);
    addAttribute("vec3", "faceNormal", faceNormalData);
}