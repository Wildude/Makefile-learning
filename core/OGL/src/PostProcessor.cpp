#include <PostProcessor.hpp>
/*
std::vector<Mesh> rectMeshs;
    std::vector<Material> effects;
    public:
    Renderer* renderer;
    std::vector<Scene> sceneList;
    std::vector<Camera*> cameraList;
    std::vector<RenderTarget*> renderTargetList;
    RenderTarget* finalRenderTarget;
    // reusable elements for added effects
    Camera orthoCamera;
    GeoRect rectGeo;
*/
PostProcessor::PostProcessor(Renderer& rend, const Scene& scene, 
    Camera& camera, RenderTarget* finalRender):
    renderer(&rend), finalRenderTarget(finalRender),
    orthoCamera(),
    // generate a rectangle already aligned with clip space
    // no matrix transformations will be applied as a result
    rectGeo(1.0f, true)
{
    sceneList.push_back(scene);
    cameraList.push_back(&camera);
    renderTargetList.push_back(finalRenderTarget);
    // camera aligned with clip space by default
    orthoCamera.setOrthographic(-1,1, -1,1, 1,-1);
}
void PostProcessor::addEffect(const Material& effect){
    vflt resolution = {800, 600};
    // int size = renderTargetList.size(); // may be unused
    // change the previous entry in the render target list
    // to this newly created render target
    renderTargetList.back() = new RenderTarget(resolution);
    // the effect in this render pass will use
    // the texture that was written to
    // in the previous render pass
    
    effects.push_back(Material(effect));
    effects.back().getUniforms("tex").getData() =
    vflt({(float)renderTargetList.back()->getTexture().getTexRef(), 1 });
    rectMeshs.push_back(Mesh(&rectGeo, &effects.back()));
    sceneList.push_back(Scene());
    sceneList.back().add(rectMeshs.back());
    rectMeshs.back().setParent(NULL);
    renderTargetList.push_back(finalRenderTarget);
    //
    cameraList.push_back(&orthoCamera);
}
void PostProcessor::render(){
    int passes = sceneList.size();
    for(int n = 0; n < passes; n++){
        std::cout << " debugging\n";
        if(renderTargetList[n])std::cout << " framebuff" << n << ": " << renderTargetList[n]->getFrameBufferRef() << std::endl;
        renderer->setTarget(renderTargetList[n]);
        std::cout << " target set\n";
        renderer->render(sceneList[n], *cameraList[n]);
    }
    exit(0);
}