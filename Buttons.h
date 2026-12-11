// Class for characters the presenter and the player

#include <iostream> 
#ifndef BUTTONS_H
#define BUTTONS_H
#include "raylib.h"
using namespace std;
class Buttons {
    public:
    Buttons()=default;
    Buttons(int x, int y, int w, int h, Color color, Font font,int size, const char* text, bool clicked, Color textColor);
    int GetPosX(){
    return posX;
   }
   int GetPosY(){
    return posY;
   }
   void RenderButton();
   int GetWidth(){
    return width;
   }
    int GetHeight(){
    return height;
   }
    bool IsitClicked(){
    return isClicked;
   }
   int GetFontSize(){
        return buttonFontSize;
   }
    private:
    int posX=0;
    int posY=0;
    int width=0;
    int height=0;
    bool isClicked=false;
    Color buttonColor;
    Font buttonFont;
    Rectangle buttonRec;
    const char* buttonText=nullptr;
    Color textcolor;
    int buttonFontSize=0;
};




#endif
