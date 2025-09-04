#include <Renderer3D.hpp>
/*
bool clrCol, clrDep, shadowsEnabled;
    int windowWidth, windowHeight;
    RenderTarget* target;
    Shadow* shadowObject;
    vflt clearColor;
*/
Renderer::Renderer(int width , int height ): clrCol(true), clrDep(true), shadowsEnabled(false),
windowWidth(width), windowHeight(height),
target(NULL), shadowObject(NULL), 
// default clear color is black
clearColor(vflt{0, 0, 0, 1})
{
    // setting clear color (to black)
    glClearColor(clearColor[0], clearColor[1], clearColor[2], clearColor[3]);
    // enabling depth testing
    glEnable(GL_DEPTH_TEST);
    // required for antialiasing
    glEnable(GL_MULTISAMPLE);
    // required for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}
Shadow* Renderer::getShadowObject(){
    return shadowObject;
}
void Renderer::setShadow(Shadow* shadow){
    if(shadowObject)delete shadowObject;
    shadowObject = shadow;
}
void Renderer::setShadow(Shadow& shadow){
    if(shadowObject)delete shadowObject;
    shadowObject = &shadow;
}
void Renderer::enableShadows(DirectionalLight& shadowLight, 
    float strength , 
    const vflt& resolution, 
    float bias
){
    shadowsEnabled = true;
    if(!shadowObject){
        //std::cout << " shadow created\n";
        shadowObject = new Shadow(shadowLight, strength, resolution, bias);
    }
    else{
        //std::cout << " shadow edited\n";
        shadowObject->lightSource = &shadowLight;
        shadowObject->strength = strength;
        shadowObject->renderTarget.setResolution(resolution);
        shadowObject->bias = bias;
    }
    
}
 void Renderer::setTarget(RenderTarget* ntarget ){
    target = ntarget;
}
 void Renderer::setTarget(RenderTarget& ntarget){
    target = &ntarget;
}
 void Renderer::setClrCol(bool val){
    clrCol = val;
}
 void Renderer::setClrDep(bool val){
    clrDep = val;
}
 void Renderer::toogleCol(){
    setClrCol(!clrCol);
}
 void Renderer::toogleDep(){
    setClrCol(!clrDep);
}
//

void Renderer::setClearColor(float r, float g, float b, float a){
    clearColor[0] = r; clearColor[1] = g; clearColor[2] = b; clearColor[3] = a;
    glClearColor(r, g, b, a);
}
void Renderer::render(Scene& scene, Camera& camera){
    //std::cout << " rendering scene\n";
    //extract all mesh objects in the scene graph
    std::vector<Object3D*> objlist = scene.getDescendentList();
    if(objlist.size() == 2){
        objlist[1]->setType(OBJ_MESH);
    }
    for(Object3D* obj : objlist){
        // std::cout << " Obj(" << obj->getType() << ") = " << obj->getOBJType() << std::endl;
    }
    //std::cout << " descendants collected\n";
    std::vector<Mesh*> meshlist;
    std::vector<Light*> lightlist;
    for(Object3D* obj : objlist){
        if(obj->getType() == OBJ_MESH){
            // std::cout << " MESH ADDED\n";
            meshlist.push_back(static_cast<Mesh*>(obj));    
        }
        else if(obj->getType() == OBJ_LIGHT){
            lightlist.push_back(static_cast<Light*>(obj));
        }
    }
    //std::cout << ' ' << meshlist.size() << " meshes found out of " << objlist.size() << "\n";
    //std::cout << ' ' << lightlist.size() << " lights found out of " << objlist.size() << "\n";
    // scenes support 4 lights; precisely 4 must be present
    while(lightlist.size() < 4)lightlist.push_back(new Light(AMBIENT));
    // shadow pass start ---------------------------
    if (shadowsEnabled){
        // set render target properties
        OGL::bindFrameBuff(shadowObject->renderTarget.getFrameBufferRef());
        glViewport(0,0, shadowObject->renderTarget.getWidth(), shadowObject->renderTarget.getHeight());
        // set default color to white,
        //   used when no objects present to cast shadows
        glClearColor(1,1,1,1);
        glClear(GL_COLOR_BUFFER_BIT);
        glClear(GL_DEPTH_BUFFER_BIT);
        // reset original clear color
        glClearColor(
        clearColor[0], clearColor[1],
        clearColor[2], clearColor[3] );
        // everything in the scene gets rendered with depthMaterial
        // so only need to call glUseProgram & set matrices once
        glUseProgram( shadowObject->material.getProgramRef() );
        shadowObject->updateInternal();
        for (Mesh* mesh : meshlist)
        {
            // skip invisible meshes
            if (!mesh->getVisible()) continue;
            // only triangle-based meshes cast shadows
            if (mesh->getMaterial()->getDrawStyle() != GL_TRIANGLES) continue;
            // bind VAO
            OGL::bindVAO(mesh->getVAOref());
            // update transform data
            shadowObject->material.getUniforms("modelMatrix").getData() = mesh->getWorldMatrix();
            // update uniforms (matrix data) in shadow material
            for (auto& uniform : shadowObject->material.getUniforms()) uniform.second.uploadData();
            // no render settings to update
            glDrawArrays( GL_TRIANGLES, 0, mesh->getGeometry()->getVertexCount());
        }
    }
    // shadow pass end ---------------------------
    // activate render target
    if (target == NULL)
    {
        // set render target to window
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0,0, windowWidth, windowHeight); 
    }
    else
    {
        // std::cout << " binding framebuff: " << target->getFrameBufferRef() << std::endl;
        // set render target properties
        glBindFramebuffer(GL_FRAMEBUFFER, 
        target->getFrameBufferRef());
        glViewport(0,0, target->getWidth(), target->getHeight());
    }
    // clear color and depth buffers
    if(clrCol) glClear(GL_COLOR_BUFFER_BIT);
    if(clrDep) glClear(GL_DEPTH_BUFFER_BIT);
    // update camera view (calculate inverse)
    //std::cout << " updating camera\n";
    camera.updateView();
    
    for(Mesh* mesh : meshlist){
        // std::cout << " in mesh loop: ";
        // if not visible continue to the next mesh
        if(!mesh->getVisible())continue;
        // std::cout << " after visible check\n";
        // use the material's program
        glUseProgram(mesh->getMaterial()->getProgramRef());
        //std::cout << " after useprogram \n";
        // bind VAO
        OGL::bindVAO(mesh->getVAOref());
        //std::cout << " after VAO ref\n";
        // update uniform values stored outside of material
        
        mesh->getMaterial()->getUniforms("modelMatrix").getData() = mesh->getWorldMatrix();
        // std::cout << " after model matrix\n";
        mesh->getMaterial()->getUniforms("viewMatrix").getData() = camera.getView();
        //std::cout << " after view matrices\n";
        mesh->getMaterial()->getUniforms("projectionMatrix").getData() = camera.getProjection();
        //std::cout << " after projection matrices\n";
        // if material uses light data, add lights from list
        // std::cout << " checking light:\n";
        if ( mesh->getMaterial()->checkUniforms("light0") )
        {
            //std::cout << " light found\n";
            for (int lightNumber = 0; lightNumber < 4; lightNumber++)
            {
                std::string lightName = "light" + std::to_string(lightNumber);
                Light lightObject = *lightlist[lightNumber];
                MatrixfND lightMat(lightObject.getTransform());
                lightMat.addrow(vflt({(float)lightObject.lightType, 0, 0, 0}));
                lightMat.addrow(vflt({lightObject.color[0], lightObject.color[1], lightObject.color[2], 0}));
                lightMat.addrow(vflt({lightObject.attenuation[0], lightObject.attenuation[1], lightObject.attenuation[2], 0}));
                if(lightMat.getRows() != 7){
                    throw std::invalid_argument("light mat size is not 7");
                }
                // std::cout << " got: " << &mesh->getMaterial()->getUniforms(lightName)
                // << " -> " << mesh->getMaterial()->getUniforms(lightName).getVarMap() << std::endl;
                mesh->getMaterial()->getUniforms(lightName).getData() = lightMat;
                // std::cout << "processed " << lightName << std::endl;
            }   
            // std::cout << " checking specular lighting\n";
            if ( mesh->getMaterial()->checkUniforms("viewPosition") )
            {
                // std::cout << " specular light found\n";
                mesh->getMaterial()->getUniforms("viewPosition").getData() = camera.getWorldPosition();
            }
        }
        // std::cout << " outed\n";
        
        // add shadow data if enabled and used by shader
        if ( shadowsEnabled && mesh->getMaterial()->checkUniforms("shadow0") ){
            MatrixfND shadowMatrix;
            /* shadowMatrix (10, 4)
            * rows [0 - 3] => projection matrix
            * rows [4 - 7] => view matrix
            * row  [8] => direction vector
            * row  [9] => texRef[0], strength[1], bias[2]
            */
            //std::cout << "projection matrix: \n";
            //std::cout << shadowObject->camera.getProjection() << std::endl;
            //std::cout << "view matrix: \n";
            //std::cout << shadowObject->camera.getView() << std::endl;
            //std::cout << " direction: " << shadowObject->lightSource.getDirection() << std::endl;
            //std::cout << " texref, sgth, bias: " << (float)shadowObject->renderTarget.getTexture().getTexRef() << " " 
            //<< shadowObject->strength << " " << shadowObject->bias << std::endl;
            shadowMatrix.appendMat(shadowObject->camera.getProjection());
            shadowMatrix.appendMat(shadowObject->camera.getView());
            //
            vflt direction = shadowObject->lightSource->getDirection().getData();
            direction.push_back(0.0f);
            shadowMatrix.addrow(direction);
            //
            shadowMatrix.addrow(
                vflt{
                        (float)shadowObject->renderTarget.getTexture().getTexRef(), 
                        shadowObject->strength, shadowObject->bias, 0.0f
                }
            );
            mesh->getMaterial()->getUniforms("shadow0").getData() = shadowMatrix;
            // std::cout << " shadow matrix: " << shadowMatrix.getRows() << "x" << shadowMatrix.getCols() << "\n";
            //std::cout << shadowMatrix << std::endl;
        }
        //*/
        //std::cout << " before getUniforms\n";
        for(auto& uniform : mesh->getMaterial()->getUniforms()){
            // std::cout << " uploading data: " << uniform.first << std::endl;
            // std::cout << " in get uniforms\n";
            try{uniform.second.uploadData();}
            catch(const std::out_of_range& excep){
//                  std::cout << " was using map pointer: " << uniform.second.getVarMap() << std::endl;
//                std::cout << " key: not found: " << excep.what() << std::endl;
            }
        }
    //      std::cout << " before apply settings\n";
        for(auto& setting : mesh->getMaterial()->getRenderSettings())setting.second.applySetting();
    //    std::cout << " before drawarrays\n";
        glDrawArrays(mesh->getMaterial()->getDrawStyle(), 0, mesh->getGeometry()->getVertexCount());
        //
    }
}