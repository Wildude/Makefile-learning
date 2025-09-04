#include <textbox.hpp>
#include <window.hpp>
#include <textInputHandler.hpp>
int main(int argn, char** args){
    WINDOW win;
    std::cout << "test1" << std::endl;
    win.crtB();
    TextBox tbox("../fonts/nyala.ttf");
    tbox.settext("HEY");
    TextInputHandler input;
    //tbox.setcol1(255, 0, 0, 0);
    //tbox.setcol2(0, 0, 255, 0);
    tbox.setboxpos(win.getw()/2, win.geth()/2);
    SDL_Texture* texture;
    while(!input.shouldQuit()){
        SDL_SetRenderDrawColor(win.getren(), 255, 0, 0, 255);
        SDL_RenderDrawRect(win.getren(), &tbox.getBox());
        SDL_SetRenderDrawColor(win.getren(), 255, 255, 255, 255);
        input.update();
        if(input.isMouseDown(SDL_BUTTON_LEFT)){
            tbox.setboxpos(input.getMouseX(), input.getMouseY());
        }
        if(input.isKeyDown(SDL_SCANCODE_RETURN)){
            input.setTextUse(!input.getTextState());
        }
        tbox.settext(input.getText());
        tbox.draw(win.getren(), texture);
        win.pst();
        win.clr();
        SDL_Delay(16);
    }
    return 0;
}