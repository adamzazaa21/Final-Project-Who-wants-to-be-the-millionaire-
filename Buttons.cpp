#include "Buttons.h"
using namespace std;
#include <iostream>
Buttons::Buttons(int x, int y, int w, int h, Color color, Font font, int size, const char* text, bool clicked, Color textColor) {
    posX=x;
    posY=y;
    width=w;
    height=h;
    buttonColor=color;
    buttonFont=font;
    buttonFontSize=size;
    buttonText=text;
    isClicked=clicked;
    buttonRec={static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(width), static_cast<float>(height)};
    buttonText=text;
    isClicked=clicked;
    buttonRec={static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(width), static_cast<float>(height)};
    textcolor=textColor;

}

// Forward declaration of DrawRectangleWithText
void DrawRectangleWithText(Rectangle rec, const char* text, Font font, Color color, Color textColor);

void Buttons::RenderButton(){
    DrawRectangleRec(buttonRec, buttonColor);
    
    // Calculate text position to center it in the rectangle
    Vector2 textSize = MeasureTextEx(buttonFont, buttonText, buttonFont.baseSize, 0);
    Vector2 textPosition = { buttonRec.x + (buttonRec.width - textSize.x) / 2, buttonRec.y + (buttonRec.height - textSize.y) / 2 };
    
    // Draw the text
    DrawTextEx(buttonFont, buttonText, textPosition, buttonFont.baseSize, 0, textcolor);
    
}
