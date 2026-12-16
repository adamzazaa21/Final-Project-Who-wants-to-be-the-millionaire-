// Game idea inspired by the "Who Wants to Be a Millionaire?" show.
// Font: https://fonts.google.com/
// raylib functions: https://www.raylib.com/cheatsheet/raylib_cheatsheet_v5.5.pdf
// Color gradients: https://colorhunt.co/palette/071b2b167d8db9e4e8eeeeee

#include "raylib.h"
#include "Buttons.h"
#include "Game.h"
#include <vector>
#include <string>
#include <iostream>
using namespace std;

int screenWidth = 1300.0f;
int screenHeight = 800.0f;

// set of colors
const Color DarkBlue = { 7, 27, 43, 255 };
const Color NiceBlue = { 22, 125, 141, 255 };
const Color SkyBlue = { 185, 228, 232, 255 };
const Color Creamy = { 238, 238, 238, 255 };

// enum learned from https://www.geeksforgeeks.org/enum-in-cpp/
enum Page { MAIN, GAME, FINAL_PAGE };

int main() {
    
    Page currentPage = MAIN; // the current page is the main page

    SetConfigFlags(FLAG_MSAA_4X_HINT); // This is called anti-aliasing and it is to smooth the edges and make the fonts better. I asked Gemini why the fonts looks bad even though we use custom fonts and it suggested this tool
    
    InitWindow(screenWidth, screenHeight, "Who Wants to Be a Millionaire?");
    SetTargetFPS(60);

    Font Roberto = LoadFontEx("assets/Roberto.ttf", 60, nullptr, 0);
    SetTextureFilter(Roberto.texture, TEXTURE_FILTER_BILINEAR);
    const Font RobItalics = LoadFontEx("assets\\Roberto.Italics.ttf", 60, nullptr, 0); // Load font
    SetTextureFilter(RobItalics.texture, TEXTURE_FILTER_BILINEAR); 

    // the title
    const char* title = "Who Wants to Be a Millionaire?";
    Vector2 textSize = MeasureTextEx(RobItalics, title, 60.0f, 2.0f);
    Vector2 posTitle = { (screenWidth - textSize.x) / 2.0f, 150.0f }; // width, height

    // play button
    Buttons playButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f - 60.0f, 300, 100 }, "Play!", Roberto, 60.0f, NiceBlue, Creamy);

    // exit button       {x, y, width, height}
    Buttons exitButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f + 80.0f, 300, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);
    
    // Creating four buttons for the four answers at the bottom
    // Buttons constructor (Vector for the rectangle, text, font, font size, background color, text color)
    Buttons answerButtonA({ 20.0f,  580.0f, 620.0f, 100.0f }, "A. ", Roberto, 40.0f, NiceBlue, Creamy);
    Buttons answerButtonB({ 660.0f, 580.0f, 620.0f, 100.0f }, "B. ", Roberto, 40.0f, NiceBlue, Creamy);
    Buttons answerButtonC({ 20.0f,  690.0f, 620.0f, 100.0f }, "C. ", Roberto, 40.0f, NiceBlue, Creamy);
    Buttons answerButtonD({ 660.0f, 690.0f, 620.0f, 100.0f }, "D. ", Roberto, 40.0f, NiceBlue, Creamy);

    // Asking rectangle above the choices
    Rectangle askingRec = { 20.0f, 400.0f, 1260.0f, 150.0f };

    // loading the logo from raylib
    Texture2D logo = LoadTexture("assets\\Logo.png");
    Vector2 posLogo = { 500.0f, 80.0f };
    const float scale = 0.3f;

    // craeting color gradient for the BG
    Color top    = { 3, 12, 25, 255 };
    Color bottom = { 12, 45, 75, 255 };

    while (!WindowShouldClose()) {
        BeginDrawing();

        DrawRectangleGradientV(0, 0, screenWidth, screenHeight, top, bottom); // Craetes a wonderful BG

        switch (currentPage) {
            case MAIN:
                // Who Wants to Be a Millionaire? title
                DrawTextEx(RobItalics, title, posTitle, 60.0f, 2.0f, Creamy);
                playButton.Draw(); // Displaying the play button
                exitButton.Draw(); // Displaying the exit button

                if (playButton.Update()) { // means if the play button is clicked
                    currentPage = GAME;
                }
                if (exitButton.Update()) { // means if the exit button is clicked
                    CloseWindow();
                    return 0;
                }
                break;
            case GAME:

                // Clearing the leftovers
                DrawRectangleGradientV(0, 0, screenWidth, screenHeight, top, bottom);

                // Drawing the buttons
                answerButtonA.Draw();
                answerButtonB.Draw();
                answerButtonC.Draw();
                answerButtonD.Draw();

                // Drawing the asking rectangle
                DrawRectangleRounded(askingRec, 0.25f, 8, NiceBlue);
                //          logo, x, y, tint(white is normal)
                DrawTextureEx(logo, posLogo, 0.0f, scale, WHITE);

                // Creates a good BG behind the logo
                DrawCircleGradient(screenWidth / 2, 250, 350, Fade(NiceBlue, 0.35f), BLANK);


                break;
            case FINAL_PAGE:

                // Clearing the leftovers
                DrawRectangleGradientV(0, 0, screenWidth, screenHeight, top, bottom)

                break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
