#include "Buttons.h"
using namespace std;
#include <iostream>
#include "raylib.h"
#include <string>


// Rectangle(left, top, width, height)
Buttons::Buttons(Rectangle rec, // Vector of the rectangle
    const string& text,         // text
    Font f,                     // font
    float size,                 // font size
    Color background,           // background color
    Color textCol)              // text color
{
    recSize = rec;
    label = text;
    font = f;
    fontSize = size;
    color = background;
    textColor = textCol;
}

bool Buttons::IsHovered() const {
    return CheckCollisionPointRec(GetMousePosition(), recSize); // checks if the button is hovered
}

bool Buttons::Update() {
    if (!enabled) {
        return false;
    }

    // if the button is clicked
    if (IsHovered() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        pressStarted = true;
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        bool clicked = pressStarted && IsHovered(); // if the mouse is hovered and clicked, clicked is true
        pressStarted = false; // then the button will be started
        return clicked; // return true
    }
    return false;
}

void Buttons::Draw() const {
    Color fill = color; // the button's color
    if (!enabled) {
        fill = Fade(color, 0.4f); // from raylib library
    }
    else if (pressStarted && IsHovered()){
        fill = ColorBrightness(color, -0.25f);
    }
    
    else if (IsHovered()) {
        fill = ColorBrightness(color, 0.2f); // brighter by a factor of 0.2
    }

    DrawRectangleRounded(recSize, 0.25f, 8, fill); // drawing a rounded rectangle 

    // this part draws the text in the middle of the button
    float spacing = fontSize / 10.0f;
    Vector2 size = MeasureTextEx(font, label.c_str(), fontSize, spacing);  // measuring the text size
    Vector2 pos = { recSize.x + (recSize.width - size.x) / 2, recSize.y + (recSize.height - size.y) / 2 };
    DrawTextEx(font, label.c_str(), pos, fontSize, spacing, textColor);
}
