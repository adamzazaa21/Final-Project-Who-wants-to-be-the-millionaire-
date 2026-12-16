// Game idea inspired by the "Who Wants to Be a Millionaire?" show.
// Font: https://fonts.google.com/
// raylib functions: https://www.raylib.com/cheatsheet/raylib_cheatsheet_v5.5.pdf
// Color gradients: https://colorhunt.co/palette/071b2b167d8db9e4e8eeeeee
//trivia questions from https://ninequiz.com/blog/1000-random-trivia-questions-multiple-choice-with-answers

#include "raylib.h"
#include "Buttons.h"
#include "Game.h"
#include <vector>
#include <string>
#include <iostream>
#include <fstream>

using namespace std;

// Screen dimensions
int screenWidth = 1300;
int screenHeight = 800;

// Colors
const Color NiceBlue = { 22, 125, 141, 255 };
const Color Creamy = { 238, 238, 238, 255 };
const Color SkyBlue = { 185, 228, 232, 255 };
const Color DarkBlue = { 0, 51, 102, 255 };
// Pages
enum Page {
    MAIN,
    GAME,
    CORRECT,
    FINAL_PAGE
};

int main() {


    InitWindow(screenWidth, screenHeight, "Who Wants to Be a Millionaire?");
//load fonts and textures
    Font Roberto = LoadFontEx("assets/Roberto.ttf", 60, nullptr, 0);
    Font RobItalics = LoadFontEx("assets/Roberto.Italics.ttf", 60, nullptr, 0);
    // Background gradient colors
    Color top = { 0, 51, 102, 255 };
    Color bottom = { 22, 125, 141, 255 };

    Texture2D logo = LoadTexture("assets\\Logo.png");
    Vector2 posLogo = { 500.0f, 80.0f };
    const float scale = 0.3f;
    // Create the quiz
    QuizGame quiz(Roberto);

    // Starting page
    Page currentPage = MAIN;

    bool won = false;

    SetTargetFPS(60);

    // Title
   const char* title = "Who Wants to Be a Millionaire?";
    Vector2 textSize = MeasureTextEx(RobItalics, title, 60.0f, 2.0f);
    Vector2 posTitle = { (screenWidth - textSize.x) / 2.0f, 150.0f }; // width, height

int textWidth = MeasureText(title, 30);

float x = (GetScreenWidth() - textWidth) / 2;
float y = (GetScreenHeight() - 30) / 2;

  
    
    // play button
    Buttons playButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f - 60.0f, 300, 100 }, "Play!", Roberto, 60.0f, NiceBlue, Creamy);

    // exit button       {x, y, width, height}
    Buttons exitButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f + 80.0f, 300, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);

    // Main game loop
    while (!WindowShouldClose()) {

        BeginDrawing();

        DrawRectangleGradientV(0, 0, screenWidth, screenHeight, top, bottom); // Craetes a wonderful BG

        ClearBackground(DarkBlue);

        switch (currentPage) {

            // MAIN PAGE
            case MAIN: {

       DrawTextEx(RobItalics, title, posTitle, 60.0f, 2.0f, Creamy);

                playButton.Draw();
                exitButton.Draw();

                // Play button
                if (playButton.Update()) {

                    if (quiz.Load()) {
                        quiz.Reset();
                        currentPage = GAME;
                    }
                }

                // Exit button
                if (exitButton.Update()) {
                    break;
                }

                break;
            }

            // GAME PAGE
            case GAME: {

                quiz.DrawQuestion();
    DrawTextureEx(logo, posLogo, 0.0f, scale, WHITE);
                // Creates a good BG behind the logo
                DrawCircleGradient(screenWidth / 2, 250, 350, Fade(NiceBlue, 0.35f), BLANK);
                int clicked = quiz.GetClickedChoice();

                if (clicked != -1) {

                    if (quiz.IsCorrect(clicked)) {
                        currentPage = CORRECT;
                    }
                    else {
                        won = false;
                        currentPage = FINAL_PAGE;
                    }
                  

                }

                break;
            }

            // CORRECT ANSWER PAGE
            case CORRECT: {

                if (quiz.IsFinished()) {

                    won = true;
                    currentPage = FINAL_PAGE;

                }
                else {

                    quiz.NextQuestion();
                    currentPage = GAME;

                }

                break;
            }

            // FINAL PAGE
            case FINAL_PAGE: {

                if (won) {

                    DrawTextEx( Roberto, "CONGRATULATIONS!",{ 400, 250 }, 55.0f, 2.0f,SkyBlue);

                }
                else {

                    DrawTextEx(
                        Roberto,
                        "GAME OVER!",
                        { 450, 250 },
                        55.0f,
                        2.0f,
                        Creamy
                    );

                }

                break;
            }
        }

        EndDrawing();
    }

    // Clean up
    UnloadFont(Roberto);
    UnloadFont(RobItalics);

    CloseWindow();

    return 0;
}
