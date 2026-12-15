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

    InitWindow(screenWidth, screenHeight, "Who Wants to Be a Millionaire?");
    SetTargetFPS(60);
    const Font Roberto = LoadFont("assets\\Roberto.ttf"); // Load font 
    const Font RobItalics = LoadFont("assets\\Roberto.Italics.ttf"); // Load font

    // the title
    const char* title = "Who Wants to Be a Millionaire?";
    Vector2 textSize = MeasureTextEx(RobItalics, title, 60.0f, 2.0f);
    Vector2 position = { (screenWidth - textSize.x) / 2.0f, 150.0f }; // width, height

    // play button
    Buttons playButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f - 60.0f, 300, 100 }, "Play!", Roberto, 60.0f, NiceBlue, Creamy);

    // exit button       {x, y, width, height}
    Buttons exitButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f + 80.0f, 300, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);
    
    // Creating four buttons for the four answers at the bottom
    Buttons answerButton1({ 0.0f,     (screenHeight * (3.0f / 8.0f)) + 200.0f,   650.0f, 150.0f }, "A. ", Roberto, 40.0f, NiceBlue, Creamy);
    Buttons answerButton2({ screenWidth / 2.0f,     (screenHeight * (3.0f / 8.0f)) + 200.0f,   650.0f, 150.0f }, "B. ", Roberto, 40.0f, NiceBlue, Creamy);
    Buttons answerButton3({ 0.0f,    screenWidth / 2.0f,   650.0f, 150.0f }, "C. ", Roberto, 40.0f, NiceBlue, Creamy);
    Buttons answerButton4({ screenWidth / 2.0f,     screenWidth / 2.0f,   650.0f, 150.0f }, "D. ", Roberto, 40.0f, NiceBlue, Creamy);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DarkBlue);

        switch (currentPage) {
            case MAIN:
                // Who Wants to Be a Millionaire? title
                DrawTextEx(RobItalics, title, position, 60.0f, 2.0f, Creamy);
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
                ClearBackground(DarkBlue);

                // Displaying the answer buttons
                answerButton1.Draw();
                answerButton2.Draw();
                answerButton3.Draw();
                answerButton4.Draw();
                break;
            case FINAL_PAGE:
                // Final page logic goes here
                break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
