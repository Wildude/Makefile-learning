#include <Shadow.hpp>
Shadow::Shadow(
    DirectionalLight& lightSrc, 
    float strgth , 
    const vflt& resolution,
    float bias_
):
lightSource(&lightSrc), 
renderTarget( resolution, GL_NEAREST, GL_NEAREST, GL_CLAMP_TO_BORDER ), 
strength(strgth), bias(bias_)
{
    setCameraBounds(-5,5, -5,5, 0,20);
    lightSource->add( camera );
}
void Shadow::setCameraBounds(double left, double right,
double bottom, double top, double near, double far){
    camera.setOrthographic(left, right,
    bottom, top, near, far);
}
void Shadow::updateInternal(){
    camera.updateView();
    material.getUniforms("viewMatrix").getData() = camera.getView();
    material.getUniforms("projectionMatrix").getData() = camera.getProjection();
}