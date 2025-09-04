#include <MovementRig.hpp>
float MovementRig::getDeltaUnits() const {
    return deltaUnits;
}
float MovementRig::getDeltaDegrees() const {
    return deltaDegrees;
}
Object3D& MovementRig::getLookAttachment(){
    return lookAttachment;
}
const Object3D& MovementRig::getLookAttachment() const {
    return lookAttachment;
}
SDL_Scancode& MovementRig::getKeyMap(const std::string& key){
    return keyMap.at(key);
}
SDL_Scancode MovementRig::getKeyMap(const std::string& key) const {
    return keyMap.at(key);
}
std::unordered_map<std::string, SDL_Scancode>& MovementRig::getKeyMap(){
    return keyMap;
}
//
MovementRig::MovementRig(float units , float degrees ): Object3D(), lookAttachment(), 
deltaUnits(units), deltaDegrees(degrees){
    this->add(lookAttachment);

    keyMap["move_forwards"] =  SDL_SCANCODE_W;
    keyMap["move_backwards"] = SDL_SCANCODE_S;
    keyMap["move_left"] =      SDL_SCANCODE_A;
    keyMap["move_right"] =     SDL_SCANCODE_D;

    keyMap["move_up"] =        SDL_SCANCODE_R;
    keyMap["move_down"] =      SDL_SCANCODE_F;

    keyMap["turn_left"] =      SDL_SCANCODE_Q;
    keyMap["turn_right"] =     SDL_SCANCODE_E;

    keyMap["look_up"] =        SDL_SCANCODE_T;
    keyMap["look_down"] =      SDL_SCANCODE_G;
}
void MovementRig::attach(Object3D* obj){
    lookAttachment.add(obj);
}
void MovementRig::attach(Object3D& obj){
    lookAttachment.add(obj);
}
// takes input 
void MovementRig::update(InputManager& input, float deltaTime){
    float moveAmount = deltaUnits * deltaTime,
    rotateAmount = to_rad(deltaDegrees) * deltaTime;
    if (input.isKeyDown(keyMap.at("move_forwards")))
    translate( 0, 0, -moveAmount, true );
    if (input.isKeyDown(keyMap.at("move_backwards")))
    translate( 0, 0, moveAmount, true );
    if (input.isKeyDown(keyMap.at("move_right")))
    translate( moveAmount, 0, 0, true );
    if (input.isKeyDown(keyMap.at("move_left")))
    translate( -moveAmount, 0, 0, true );
    if (input.isKeyDown(keyMap.at("move_up")))
    translate( 0, moveAmount, 0, true );
    if (input.isKeyDown(keyMap.at("move_down")))
    translate( 0, -moveAmount, 0, true );
    if (input.isKeyDown(keyMap.at("turn_right")))
    rotateY( -rotateAmount, true );
    if (input.isKeyDown(keyMap.at("turn_left")))
    rotateY( rotateAmount, true );
    if (input.isKeyDown(keyMap.at("look_up")))
    lookAttachment.rotateX( rotateAmount, true );
    if (input.isKeyDown(keyMap.at("look_down")))
    lookAttachment.rotateX( -rotateAmount, true );
}