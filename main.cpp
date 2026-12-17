// Game idea inspired by the "Who Wants to Be a Millionaire?" show.
// Font: https://fonts.google.com/
// raylib functions: https://www.raylib.com/cheatsheet/raylib_cheatsheet_v5.5.pdf
// Color gradients: https://colorhunt.co/palette/071b2b167d8db9e4e8eeeeee
// Sound effects: https://pixabay.com/sound-effects/search/correct%20answer/?pagi=2
// Background sound: https://pixabay.com/music/search/thinking/

#include "raylib.h"
#include "Buttons.h"
#include <vector>
#include <string>
#include <iostream>
#include "Game.h"
#include <sstream> // Suggested by Claude for visuals, more details is below in the DrawTextWrapped function
using namespace std;

int screenWidth = 1300.0f;
int screenHeight = 800.0f;

// set of colors
const Color DarkBlue = { 7, 27, 43, 255 };
const Color NiceBlue = { 22, 125, 141, 255 };
const Color SkyBlue = { 185, 228, 232, 255 };
const Color Creamy = { 238, 238, 238, 255 };

const Color CorrectGreen = { 46, 160, 67, 255 };
const Color WrongRed     = { 200, 55, 55, 255 };

// enum learned from https://www.geeksforgeeks.org/enum-in-cpp/
enum Page { MAIN, GAME, FINAL_PAGE };

// this function is used to show the question and its 4 choices on the buttons
void ShowQuestion(QuizGame& game, Buttons answerButtons[]) {
    for (int i = 0; i < 4; i++) {
        answerButtons[i].SetLabel(string(1, 'A' + i) + ". " + game.Current().GetChoice(i));
        answerButtons[i].SetColor(NiceBlue);
    }
}

// Draws text word-wrapped and centered inside a rectangle
void DrawTextWrapped(const Font& font, const string& text, Rectangle box, float fontSize, Color color) {
    float spacing = fontSize / 10.0f;
    float maxWidth = box.width - 50.0f;       // 25px padding each side
    float lineHeight = fontSize * 1.2f;

    vector<string> lines;
    string line, word;

    /*a way of reading the text word by word and checking if it fits in the rectangle, if not, it goes to the next line
    I asked claude how to display the text in the rectangle without going out of bounds and it suggested this approach 
    by also including the sstream library too*/

    stringstream ss(text);
    while (ss >> word) {
        string test = line.empty() ? word : line + " " + word;
        if (!line.empty() && MeasureTextEx(font, test.c_str(), fontSize, spacing).x > maxWidth) {
            lines.push_back(line);
            line = word;
        } else {
            line = test;
        }
    }
    if (!line.empty()) lines.push_back(line);

    float y = box.y + (box.height - lines.size() * lineHeight) / 2.0f;
    for (const string& l : lines) {
        Vector2 size = MeasureTextEx(font, l.c_str(), fontSize, spacing);
        DrawTextEx(font, l.c_str(), { box.x + (box.width - size.x) / 2.0f, y }, fontSize, spacing, color);
        y += lineHeight;
    }
}

int main() {

    Page currentPage = MAIN; // the current page is the main page

    /*// This is called anti-aliasing and it is to smooth the edges and make the fonts better. 
    I asked Gemini why the fonts looks bad even though we use custom fonts and it suggested this tool*/
    SetConfigFlags(FLAG_MSAA_4X_HINT); 

    InitWindow(screenWidth, screenHeight, "Who Wants to Be a Millionaire?");
    Image icon = LoadImage("assets\\Logo.png");
    SetWindowIcon(icon);
    UnloadImage(icon);        // the window keeps its own copy
    InitAudioDevice();

    Music menuMusic = LoadMusicStream("assets\\BGMusic.mp3");
    PlayMusicStream(menuMusic);
    // MUSIC FADE IN/OUT
    const float musicVolumeStart = 0.5f;
    float musicVolume = musicVolumeStart;
    bool musicFading = false;
    const float fadeSeconds = 2.0f;
    SetMusicVolume(menuMusic, musicVolume);

    SetTargetFPS(60);

    Font Roberto = LoadFontEx("assets\\Roberto.ttf", 60, nullptr, 0);
    SetTextureFilter(Roberto.texture, TEXTURE_FILTER_BILINEAR);
    const Font RobItalics = LoadFontEx("assets\\Roberto.Italics.ttf", 60, nullptr, 0); // Load font
    SetTextureFilter(RobItalics.texture, TEXTURE_FILTER_BILINEAR);

    // the title
    const char* title = "Who Wants to Be a Millionaire?";
    Vector2 textSize = MeasureTextEx(RobItalics, title, 60.0f, 2.0f);
    Vector2 posTitle = { (screenWidth - textSize.x) / 2.0f, 100.0f }; // width, height

    // play button
    Buttons playButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f - 60.0f + 150.0f, 300, 100 }, "Play!", Roberto, 60.0f, NiceBlue, Creamy);

    // exit button       {x, y, width, height}
    Buttons exitButton({ screenWidth /2.0f - 150.0f, screenHeight / 2.0f + 80.0f + 130.0f, 300, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);

    // play again button (final page)
    Buttons againButton({ screenWidth / 2.0f - 200.0f, 520.0f, 400, 100 }, "Play Again", Roberto, 60.0f, NiceBlue, Creamy);
    // Exit button (final page)
    Buttons exitButtonFinal({ screenWidth / 2.0f - 200.0f, 640.0f, 400, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);

    // Creating four buttons for the four answers at the bottom
    // Buttons constructor (Vector for the rectangle, text, font, font size, background color, text color)
    Buttons answerButtons[4] = {
    Buttons({ 20.0f,  580.0f, 620.0f, 100.0f }, "", Roberto, 40.0f, NiceBlue, Creamy),
    Buttons({ 660.0f, 580.0f, 620.0f, 100.0f }, "", Roberto, 40.0f, NiceBlue, Creamy),
    Buttons({ 20.0f,  690.0f, 620.0f, 100.0f }, "", Roberto, 40.0f, NiceBlue, Creamy),
    Buttons({ 660.0f, 690.0f, 620.0f, 100.0f }, "", Roberto, 40.0f, NiceBlue, Creamy)
    };

    // Asking rectangle above the choices
    Rectangle askingRec = { 20.0f, 400.0f, 1260.0f, 150.0f };

    // loading the logo from raylib
    Texture2D logo = LoadTexture("assets\\Logo.png");
    Vector2 posLogo = { 500.0f, 80.0f };
    const float scale = 0.3f;

    // logo position is calculated so it is centered on the screen
    float logoX = (screenWidth - logo.width * scale) / 2.0f;

    // craeting color gradient for the BG
    Color top    = { 3, 12, 25, 255 };
    Color bottom = { 12, 45, 75, 255 };

    QuizGame game;
    bool loaded = game.Load("assets\\questions.txt", "assets\\choices.txt", "assets\\answers.txt");
    if (!loaded) playButton.SetEnabled(false);

    // loading the sounds
    Sound correctSound = LoadSound("assets\\Correct.mp3");
    Sound wrongSound   = LoadSound("assets\\Wrong.mp3");

    bool answered = false; // false = waiting for a click, true = showing green/red
    float revealTimer = 0.0f;
    bool exitRequested = false;
    bool lastCorrect = true;   // we use this so when the answer is wrong, the game ends

    while (!WindowShouldClose() && !exitRequested) {

        UpdateMusicStream(menuMusic); // playing the music
        if (musicFading) {
        musicVolume -= (musicVolumeStart / fadeSeconds) * GetFrameTime();
        if (musicVolume <= 0.0f) {
            musicVolume = 0.0f;
            StopMusicStream(menuMusic);   // now it's silent, so stopping is safe
            musicFading = false;
        }
    SetMusicVolume(menuMusic, musicVolume);
}
        BeginDrawing();

        DrawRectangleGradientV(0, 0, screenWidth, screenHeight, top, bottom); // Craetes a wonderful BG

        switch (currentPage) {
            case MAIN:
                // title: Who Wants to Be a Millionaire? 
                DrawTextEx(RobItalics, title, posTitle, 60.0f, 2.0f, Creamy);

                // drawing the logo
                DrawCircleGradient(screenWidth / 2, 400, 250, Fade(NiceBlue, 0.35f), BLANK);
                DrawTextureEx(logo, { logoX, 180.0f }, 0.0f, scale, WHITE);

                playButton.Draw(); // Displaying the play button
                exitButton.Draw(); // Displaying the exit button

                // test
                // if (!loaded) {
                //     DrawTextEx(Roberto, "Questions failed to load - see console", { 330.0f, 700.0f }, 28.0f, 2.8f, WrongRed);
                // }

                if (playButton.Update()) { // means if the play button is clicked
                    game.Start(15);                    // 15 random questions
                    ShowQuestion(game, answerButtons); // put the first question on the buttons
                    answered = false;
                    currentPage = GAME;
                }
                if (exitButton.Update()) { // means if the exit button is clicked
                    exitRequested = true;  // the loop ends, then the program closes normally
                }
                break;
            case GAME: {

                musicFading = true;

                if (!answered) {
                    for (int i = 0; i < 4; i++) {
                        if (answerButtons[i].Update()) {
                            int right = game.Current().GetCorrect();
                            bool isCorrect = game.Answer(i);
                            lastCorrect = isCorrect;
                            answerButtons[i].SetColor(isCorrect ? CorrectGreen : WrongRed);
                            answerButtons[right].SetColor(CorrectGreen);
                            PlaySound(isCorrect ? correctSound : wrongSound);

                            answered = true;
                            revealTimer = 0.0f;
                        }
                    }
                }
                else {
                    revealTimer += GetFrameTime();
                    if (revealTimer >= 2.0f) {
                        if (!lastCorrect) { // wrong answer: game over
                            currentPage = FINAL_PAGE;
                            break;
                        }
                        game.Next();
                        if (game.IsFinished()) { // answered all 15 correctly
                            currentPage = FINAL_PAGE;
                            break;
                        }
                        ShowQuestion(game, answerButtons);
                        answered = false;
                    }
                }

                // glow goes first so it sits behind everything
                DrawCircleGradient(screenWidth / 2, 250, 350, Fade(NiceBlue, 0.35f), BLANK);
                //          logo, x, y, tint(white is normal)
                DrawTextureEx(logo, posLogo, 0.0f, scale, WHITE);

                // progress and score
                DrawTextEx(Roberto, TextFormat("Question %d / %d Score: %d", game.GetIndex() + 1, game.Total(), game.GetScore()), { 20.0f, 355.0f }, 28.0f, 2.8f, SkyBlue);

                // Drawing the asking rectangle with the question inside
                DrawRectangleRounded(askingRec, 0.25f, 8, NiceBlue);
                DrawTextWrapped(Roberto, game.Current().GetText(), askingRec, 36.0f, Creamy);

                // Drawing the buttons
                for (int i = 0; i < 4; i++) {
                    answerButtons[i].Draw();
                }
                break;
            }
            case FINAL_PAGE: {

                const char* over = "Game Over";
                Vector2 s1 = MeasureTextEx(RobItalics, over, 60.0f, 2.0f);
                DrawTextEx(RobItalics, over, { (screenWidth - s1.x) / 2.0f, 200.0f }, 60.0f, 2.0f, Creamy);

                string result;
                if (game.GetScore() == game.Total()) result = "You won! All " + to_string(game.Total()) + " correct!";
                else result = "You answered " + to_string(game.GetScore()) + " correctly";
                Vector2 s2 = MeasureTextEx(Roberto, result.c_str(), 40.0f, 4.0f);
                DrawTextEx(Roberto, result.c_str(), { (screenWidth - s2.x) / 2.0f, 340.0f }, 40.0f, 4.0f, SkyBlue);

                againButton.Draw();
                exitButtonFinal.Draw();
                if (againButton.Update()) {
                    game.Start(15);
                    ShowQuestion(game, answerButtons);
                    answered = false;
                    currentPage = GAME;
                }

                if (exitButtonFinal.Update()) {
                    exitRequested = true;
                }
                break;
            }
        }


        EndDrawing();
    }

    UnloadMusicStream(menuMusic);
    UnloadSound(correctSound);
    UnloadSound(wrongSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
