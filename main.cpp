// Game idea inspired by the "Who Wants to Be a Millionaire?" show.
// Font: https://fonts.google.com/
// raylib functions: https://www.raylib.com/cheatsheet/raylib_cheatsheet_v5.5.pdf
// Color gradients: https://colorhunt.co/palette/071b2b167d8db9e4e8eeeeee

#include "raylib.h"
#include "Buttons.h"
#include <vector>
#include <string>
#include <iostream>
using namespace std;

int screenWidth = 1280;
int screenHeight = 720;

// set of colors
const Color DarkBlue = { 7, 27, 43, 255 };
const Color NiceBlue = { 22, 125, 141, 255 };
const Color SkyBlue = { 185, 228, 232, 255 };
const Color Creamy = { 238, 238, 238, 255 };
// enum learned from https://www.geeksforgeeks.org/enum-in-cpp/
enum pages {
   Main, 
   Game, 
   Final_Result

};

int main() {
    
    InitWindow(screenWidth, screenHeight, "Who Wants to Be a Millionaire?");
    SetTargetFPS(60);
    const Font OurFont = LoadFont("assets/font.ttf"); // Load font 

    Buttons playButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f - 50.0f, 300, 100 }, "Play!", OurFont, 60.0f, NiceBlue, Creamy);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DarkBlue);

        playButton.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
