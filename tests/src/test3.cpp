// Shadow rendering test
// g++ -I../src/Include -L../src/Lib -o "../Executables/ShadowTest(6_9(5)).exe" "ShadowTest(6_9(5)).cpp" -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -lSDL2_net -lz "../src/include/glad/glad.c"
// ../Executables/"ShadowTest(6_9(5))"
#include <Light.hpp>
#include <Shadow.hpp>
#include <Renderer3D.hpp>
#include <lighthelpers.hpp>
#include <LambertMaterial.hpp>
#include <phongMaterial.hpp>
#include <flatMaterial.hpp>
#include <TextureMaterial.hpp>
#include <MovementRig.hpp>
#include <rectangleGeometry.hpp>
#define PI 3.14159265358979323846
OGL::WINDOW win("Shadow test", 800, 600);
namespace Matf = MatrixFunctions;
typedef std::vector<float> vflt;
int main(int argn, char** argc){
    std::cout << " Shadow test: \n";
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    if(!win.crt()){
        std::cout << " window creation failure\n";
        return 0;
    }
    if(!OGL::initGlad()){
        std::cout << " glad initialization failure\n";
        return 0;
    }
    //
    OGL::getInfo();
    //
    Renderer renderer;
    renderer.setClearColor(0.25f, 0.25f, 0.25f, 1.0f);
    Scene scene;
    AmbientLight ambLight( vflt{0.2, 0.2, 0.2} );
    scene.add( ambLight );
    DirectionalLight dirLight( 
    vflt({1,1,1}), vflt({-1,-1,0}) );
    dirLight.setLocalPosition(vflt{2, 4, 0});
    scene.add(dirLight);
    std::cout << " Mesh DLight:\n";
    MeshDlight directionalhelper(dirLight);
    dirLight.setLocalPosition(vflt{3, 2, 0});
    dirLight.add(directionalhelper);
    //
    GeoSphere sphereG2, sphereG3;
    std::cout << " Lambert Material creation: \n";
    LambertMaterial shadowMaterial( new Texture("../images/Samples/grass.jpg"));
    shadowMaterial.enableShadow();
    Mesh sphere2(sphereG2, shadowMaterial);
    sphere2.setLocalPosition( vflt{1, 2, -1.2} );
    scene.add( sphere2 );
    Mesh sphere3(sphereG3, shadowMaterial, true);
    sphere3.setLocalPosition( vflt{-1, 1, 0} );
    scene.add( sphere3 );
    renderer.enableShadows( dirLight );
    //
    GeoSphere gSphere(50, 16, 16);
    GeoRect gbox(100.0f, 100.0f);
    TextureMaterial grassMat("../images/Samples/grass.jpg");
    Mesh grassMesh(gbox, grassMat);
    scene.add(grassMesh);
    grassMat.getUniforms("repeatUV").getData() = MatrixfND(vflt({50.0f, 50.0f}));
    grassMesh.rotateX(-PI/2, true);
    //
    // optional: render depth texture to mesh in scene.
    //  note: this object may also cast a shadow in scene.
    GeoRect rect2;
    TextureMaterial depthmat(renderer.getShadowObject()->renderTarget.getTexture());
    Mesh depthRect(rect2, depthmat);
    depthRect.setLocalPosition(vflt{3, 4, 0});
    scene.add(depthRect);
    //GeoRect rect(20.0f, 20.0f);
    //Mesh floor(rect, shadowMaterial, true);
    //floor.rotateX(-3.14/2, true);
    //scene.add(floor);
    // for non-square windows adjust aspct ratio
    Camera camera(60, 4.0f/3.0f, 0.1, 1000);
    camera.translate(1, 2, 8, false);
    /*
    MeshAxes AxesHelper(2, 8);
    AxesHelper.translate(0.0f, 0.01f, 0.0f, true);
    scene.add(AxesHelper);

    MeshGrid GridHelper(10, 10, 
    {1.0f, 1.0f, 0.0f}, {1.0f, 1.0f ,1.0f}, 2);
    GridHelper.rotateX(-PI/2, true);
    scene.add(GridHelper);
    */
    MovementRig rig(10);
    rig.attach(camera);
    scene.add(rig);
    
    InputManager input;
    float dtime = 0;
    /*
    RenderTarget shadowTarget(vflt{512, 512});
    TextureMaterial scrmat(shadowTarget.getTexture());
    GeoRect scrRect(1.5f, 1.5f);
    Mesh scrMesh(scrRect, scrmat);
    scrMesh.translate(2.5, 5, 0, true);
    scene.add(scrMesh);
    */
    std::cout << " Entering loop\n";
    while (!input.shouldQuit()) {
        input.update();
        //sphere2.rotateY(0.0123f, true);
        // view dynamic shadows;
       //   need to increase shadow camera range
        vflt target = vflt{-2, 0, 2 * sinf(dtime)};
        //
        if(input.isKeyDown(SDL_SCANCODE_UP)){
            dirLight.rotateZ(30 * 0.01, true);
        }
        if(input.isKeyDown(SDL_SCANCODE_DOWN)){
            dirLight.rotateZ(-30 * 0.01, true);
        }
        if(input.isKeyDown(SDL_SCANCODE_LEFT)){
            dirLight.rotateY(-30 * 0.01, true);
        }
        if(input.isKeyDown(SDL_SCANCODE_RIGHT)){
            dirLight.rotateY(30 * 0.01, true);
        }
        if(input.isKeyDown(SDL_SCANCODE_PAGEUP)){
            dirLight.rotateX(30 * 0.01, true);
        }
        if(input.isKeyDown(SDL_SCANCODE_PAGEDOWN)){
            dirLight.rotateX(-30 * 0.01, true);
        }
        // Move dirLight with WASD and Q/E keys
        float moveSpeed = 0.1f;
        if (input.isKeyDown(SDL_SCANCODE_I)) {
            dirLight.translate(0, moveSpeed, 0, true);
        }
        if (input.isKeyDown(SDL_SCANCODE_K)) {
            dirLight.translate(0, -moveSpeed, 0, true);
        }
        if (input.isKeyDown(SDL_SCANCODE_J)) {
            dirLight.translate(-moveSpeed, 0, 0, true);
        }
        if (input.isKeyDown(SDL_SCANCODE_L)) {
            dirLight.translate(moveSpeed, 0, 0, true);
        }
        if (input.isKeyDown(SDL_SCANCODE_U)) {
            dirLight.translate(0, 0, moveSpeed, true);
        }
        if (input.isKeyDown(SDL_SCANCODE_O)) {
            dirLight.translate(0, 0, -moveSpeed, true);
        }
        //
        rig.update(input, 0.01);
        renderer.setTarget();
        renderer.render(scene, camera);
        // optional: render scene from shadow camera
        /*
        Camera shadowCam = renderer.getShadowObject()->camera;
        renderer.setTarget(shadowTarget);
        renderer.render( scene, shadowCam );
        */
        //
        SDL_GL_SwapWindow(win.getwin());
        SDL_Delay(16);
        dtime += 0.01;
    }
    SDL_Quit();
}