#include <BasicMaterial.hpp>
BasicMaterial::BasicMaterial() : Material("../core/OGL/shaders/vertex/BasicMaterial.vert",
"../core/OGL/shaders/fragment/BasicMaterial.frag"){
    // std::cout << " creating basic material\n";
    addUniform("vec3", "baseColor", MatrixfND({1, 1, 1}, 1, 3));
    addUniform("bool", "useVertexColors", MatrixfND(vflt({0, 1}), 1, 2));
    locateUniforms();
}
PointMaterial::PointMaterial(): BasicMaterial(){
    // std::cout << ": point\n";
    drawStyle = GL_POINTS;
    addRenderSetting("pointSize", 16);
    addRenderSetting("pointSmooth", 1);
}
LineMaterial::LineMaterial(): BasicMaterial(){
    // std::cout << ": line\n";
    drawStyle = GL_LINES;
    addRenderSetting("lineWidth", 1);
}
LineMaterial::LineMaterial(const std::string& lineStyle): BasicMaterial(){
    // std::cout << ": line (" << lineStyle << ")\n";
    if(lineStyle == "segments")drawStyle = GL_LINES;
    else if(lineStyle == "connected")drawStyle = GL_LINE_STRIP;
    else if(lineStyle == "loop")drawStyle = GL_LINE_LOOP;
    else{
        std::cout << " Unknown line style: " << lineStyle << std::endl;
        drawStyle = GL_LINES;
    }
    addRenderSetting("lineWidth", 1);
}
SurfaceMaterial::SurfaceMaterial(): BasicMaterial(){
    std::cout << ": surface\n";
    drawStyle = GL_TRIANGLES;
    addRenderSetting("cullFace", 1);
    addRenderSetting("wireframe", 0);
    addRenderSetting("lineWidth", 1);
}