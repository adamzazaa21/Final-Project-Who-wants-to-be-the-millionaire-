// Game idea inspired by the "Who Wants to Be a Millionaire?" show.
// Font: https://fonts.google.com/
// raylib functions: https://www.raylib.com/cheatsheet/raylib_cheatsheet_v5.5.pdf
// Color gradients: https://colorhunt.co/palette/071b2b167d8db9e4e8eeeeee
// Sound effects: https://pixabay.com/sound-effects/search/correct%20answer/?pagi=2
// Background sound: https://pixabay.com/music/search/thinking/ and https://dn721906.ca.archive.org/0/items/tvtunes_5053/Who%20Wants%20To%20Be%20A%20Millionaire%20-%20Full.mp3
//Trivia questions from https://randomtrivia.co/1000-random-trivia-questions/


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
// all the money ladder values for all 15 questions, the first question is worth $100 and the last question is worth $1,000,000
const int MONEY_LADDER[15] = { 100, 200, 300, 500, 1000, 2000, 4000, 8000, 16000, 32000, 64000, 125000, 250000, 500000, 1000000 }; //array containing the money ladder values for all 15 questions

// set of colors
const Color DarkBlue = { 7, 27, 43, 255 };
const Color NiceBlue = { 22, 125, 141, 255 };
const Color SkyBlue = { 185, 228, 232, 255 };
const Color Creamy = { 238, 238, 238, 255 };

const Color CorrectGreen = { 46, 160, 67, 255 };
const Color WrongRed     = { 200, 55, 55, 255 };

// enum learned from https://www.geeksforgeeks.org/enum-in-cpp/
enum Page { MAIN, GAME, FINAL_PAGE,INSTRUCTIONS }; // the pages of the game, main page, game page, final page, instructions page

// this function is used to show the question and its 4 choices on the buttons
void ShowQuestion(QuizGame& game, Buttons answerButtons[]) {
    for (int i = 0; i < 4; i++) {
        answerButtons[i].SetLabel(string(1, 'A' + i) + ". " + game.Current().GetChoice(i));
        answerButtons[i].SetColor(NiceBlue);
    }
}
//when the player passes a certain amount of questions, they are guaranteed to win a certain amount of money. This function returns the guaranteed prize based on the number of correct answers.

long long GetGuaranteedPrize(int correctCount) {
    if (correctCount==1){
        return MONEY_LADDER[0]; // $100 for 1 correct answer
    }
    else if (correctCount==2){
        return MONEY_LADDER[1]; // $200 for 2 correct answers
    }
    else if (correctCount==3){
        return MONEY_LADDER[2]; // $300 for 3 correct answers
    }
    else if (correctCount==4){
        return MONEY_LADDER[3]; // $500 for 4 correct answers
    }
    else if (correctCount==5){
        return MONEY_LADDER[4]; // $1000 for 5 correct answers
    }
    else if (correctCount==6){
        return MONEY_LADDER[5]; // $2000 for 6 correct answers
    }
    else if (correctCount==7){
        return MONEY_LADDER[6]; // $4000 for 7 correct answers
    }
    else if (correctCount==8){
        return MONEY_LADDER[7]; // $8000 for 8 correct answers
    }
    else if (correctCount==9){
        return MONEY_LADDER[8]; // $16000 for 9 correct answers
    }
    else if (correctCount==10){
        return MONEY_LADDER[9]; // $32000 for 10 correct answers
    }
    else if (correctCount==11){
        return MONEY_LADDER[10]; // $64000 for 11 correct answers
    }
    else if (correctCount==12){
        return MONEY_LADDER[11]; // $125000 for 12 correct answers
    }
    else if (correctCount==13){
        return MONEY_LADDER[12]; // $250000 for 13 correct answers
    }
    else if (correctCount==14){
        return MONEY_LADDER[13]; // $500000 for 14 correct answers
    }
    else if (correctCount>=15){
        return MONEY_LADDER[14]; // $1000000 for all 15 correct answers
    }
    else{
        return 0; // no guaranteed prize for 0 correct answers
    }
    return 0;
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
    Image icon = LoadImage("assets/Logo.png");
    SetWindowIcon(icon);
    UnloadImage(icon);        // the window keeps its own copy
    InitAudioDevice();

    Music menuMusic = LoadMusicStream("assets/Who Wants To Be A Millionaire - Full.mp3");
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
Buttons playButton({ screenWidth / 2.0f - 150.0f, screenHeight / 2.0f + 185.0f, 300, 100 }, "Play!", Roberto, 60.0f, NiceBlue, Creamy);
// exit button
Buttons exitButton({ screenWidth / 2.0f - 150.0f, screenHeight / 2.0f + 305.0f, 300, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);
// play again button (final page)
  Buttons againButton({ screenWidth / 2.0f - 200.0f, 520.0f, 400, 100 }, "Play Again", Roberto, 60.0f, NiceBlue, Creamy);
    Buttons exitButtonFinal({ screenWidth / 2.0f - 200.0f, 640.0f, 400, 100 }, "Exit", Roberto, 60.0f, NiceBlue, Creamy);
    // Instructions button (main page)
Buttons InstructionsButton({ screenWidth / 2.0f - 190.0f, screenHeight / 2.0f + 65.0f, 380, 100 }, "Instructions", Roberto, 46.0f, NiceBlue, Creamy);    
// back button (instructions page)
Buttons backButton({ screenWidth / 2.0f - 200.0f, 640.0f, 400, 100 }, "Back", Roberto, 60.0f, NiceBlue, Creamy);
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
               if (!loaded) DrawTextEx(Roberto, "LOAD FAILED", { 20.0f, 20.0f }, 30.0f, 2.0f, WrongRed);
                playButton.Draw(); // Displaying the play button
                exitButton.Draw(); // Displaying the exit button
                InstructionsButton.Draw(); // Displaying the instructions button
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
                if (InstructionsButton.Update()) {
                    currentPage = INSTRUCTIONS;
                }
                break;
           case GAME: {
              musicFading = true; // fade out the music when the game starts
 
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

                // progress, prize, and score
                int qIndex = game.GetIndex();
                long long currentPrize = (qIndex >= 0 && qIndex < 15) ? MONEY_LADDER[qIndex] : 0;
                DrawTextEx(
                    Roberto,
                    TextFormat("Question %d / %d  |  For $%lld  |  Score: %d",
                               qIndex + 1, game.Total(), currentPrize, game.GetScore()),
                    { 20.0f, 355.0f }, 28.0f, 2.8f, SkyBlue
                );

                // Drawing the asking rectangle with the question inside
                DrawRectangleRounded(askingRec, 0.25f, 8, NiceBlue);
                DrawTextWrapped(Roberto, game.Current().GetText(), askingRec, 36.0f, Creamy);

                // Drawing the buttons
                for (int i = 0; i < 4; i++) {
                    answerButtons[i].Draw();
                }
                break;
            }
            case INSTRUCTIONS:{

                 // glow goes first so it sits behind everything
                DrawCircleGradient(screenWidth / 2, 250, 350, Fade(NiceBlue, 0.35f), BLANK);
//          logo, x, y, tint(white is normal)
DrawTextureEx(logo, posLogo, 0.0f, scale, WHITE);

float logoBottomY = posLogo.y + logo.height * scale;
float y = logoBottomY + 24.0f;
float x = screenWidth / 2.0f - 360.0f;
float size = 28.0f;
float gap = 38.0f;

DrawTextEx(Roberto, "The rules are simple:", { x, y }, size, 2.0f, Creamy);
DrawTextEx(Roberto, "Answer all 15 questions correctly to win $1,000,000!", { x, y + gap }, size, 2.0f, Creamy);
DrawTextEx(Roberto, "If you answer a question incorrectly, you wil get the last amount you earned.", { x, y + gap * 2 }, size, 2.0f, Creamy);
DrawTextEx(Roberto, "To start the game, click the 'back' button. , and then click the 'play' button.", { x, y + gap * 3 }, size, 2.0f, Creamy);
DrawTextEx(Roberto, "To exit the game, click the 'back' button. , and click the 'exit' button.", { x, y + gap * 4 }, size, 2.0f, Creamy);
                backButton.Draw();
                if (backButton.Update()) {
                    currentPage = MAIN;
                }
                break;
            }
            case FINAL_PAGE: {

                const char* over = "Game Over";
                Vector2 s1 = MeasureTextEx(RobItalics, over, 60.0f, 2.0f);
                DrawTextEx(RobItalics, over, { (screenWidth - s1.x) / 2.0f, 200.0f }, 60.0f, 2.0f, Creamy);
  string result;
if (game.GetScore() == game.Total()) {
    result = "You won $1,000,000! All " + to_string(game.Total()) + " correct!";
} else if (lastCorrect) {
    long long bank = MONEY_LADDER[game.GetScore() - 1];
    result = "You walked away with $" + to_string(bank) + "!";
} else {
    long long guaranteed = GetGuaranteedPrize(game.GetScore());
    result = "  Wrong Answer! prize: $ " + to_string(guaranteed)+"\n if you want to play again, click the play button below!\n if you want to exit, click the exit button below!";
}
DrawTextEx(Roberto, result.c_str(), { 30.0f, 350.0f }, 36.0f, 2.0f, Creamy);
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
