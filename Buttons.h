#ifndef BUTTONS_H
#define BUTTONS_H

#include "raylib.h"
#include <iostream>
#include <string>

using namespace std;

class Buttons {
public:
    Buttons(Rectangle rec, const std::string& text, Font f, float size, Color background, Color textCol);

    bool Update(); // True when clicked, base is false
    void Draw() const;

    void SetLabel(const string& newLabel) {
        label = newLabel; // label is the text name
    }
    void SetEnabled(bool value) {
        enabled = value; 
        pressStarted = false;
    }
    Rectangle GetBounds() const {
        return recSize;
    }
    float GetRecWidth() const {
        return recSize.width;
    }
    float GetRecHeight() const {
        return recSize.height;
    }
    void SetColor(Color newColor) {
        color = newColor;
    }
   
private:
    bool IsHovered() const;
    Rectangle recSize;
    string label;
    Font font;
    float fontSize;
    Color color;
    Color textColor;
    bool enabled = true;
    bool pressStarted = false; // a switch: Pressed or not pressed
};

#endif
