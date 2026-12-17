#include <iostream>
# include <fstream>
#include <string>
using namespace std;
#include "raylib.h"
#include "Game.h"
#include "Buttons.h"

    Font Roberto = LoadFont("assets/Roberto.ttf");

extern const Color NiceBlue;   // delete these two lines if the colors are
extern const Color Creamy;     // defined in a header that you include instead

QuizGame::QuizGame(Font font) : font(font), currentQuestion(0) {}
// Helper functions suggested by ChatGPT to read and trim lines from a file when prompted how to read a text file in C++ and trim whitespace from each line. The ReadLines function reads lines from a file and trims whitespace using the Trim function. The Trim function removes leading and trailing whitespace characters from a string.
string QuizGame::Trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

vector<string> QuizGame::ReadLines(const string& filename) {
    vector<string> lines;
    ifstream inFS(filename);
    if (!inFS.is_open()) {
        cout << "Could not open file " << filename << "." << endl;
        return lines;
    }
    string line;
    while (getline(inFS, line)) {
        line = Trim(line);
        if (!line.empty()) lines.push_back(line);
    }
    return lines;
}

bool QuizGame::Load() {
    questions = ReadLines("questions.txt");
    choices   = ReadLines("choices.txt");
    answers   = ReadLines("answers.txt");

    linkedQuestion.clear();  linkedRightAnswer.clear();
    linkedChoiceA.clear();   linkedChoiceB.clear();
    linkedChoiceC.clear();   linkedChoiceD.clear();

    if (questions.empty()) { cout << "Error: no questions loaded." << endl; return false; }
    if (choices.size() != questions.size() * 4) {
        cout << "Error: expected " << questions.size() * 4 << " choices, found " << choices.size() << "." << endl;
        return false;
    }
    if (answers.size() != questions.size()) {
        cout << "Error: expected " << questions.size() << " answers, found " << answers.size() << "." << endl;
        return false;
    }

    for (size_t i = 0; i < questions.size(); ++i) {
        size_t base = i * 4;
        linkedQuestion.push_back(questions[i]);
        linkedChoiceA.push_back(choices[base]);
        linkedChoiceB.push_back(choices[base + 1]);
        linkedChoiceC.push_back(choices[base + 2]);
        linkedChoiceD.push_back(choices[base + 3]);
        linkedRightAnswer.push_back(answers[i]);
    }
    currentQuestion = 0;
    return true;
}

void QuizGame::Reset() { currentQuestion = 0; }

Rectangle QuizGame::ChoiceRect(int i) {
    float w = 520, h = 90;
    return { 60 + (i % 2) * (w + 40), 480 + (i / 2) * (h + 30), w, h };
}

string QuizGame::ChoiceText(int q, int i) const {
    if (i == 0) return linkedChoiceA[q];
    if (i == 1) return linkedChoiceB[q];
    if (i == 2) return linkedChoiceC[q];
    return linkedChoiceD[q];
}
// used chatgpt to help me center the choices and the question on the rectangle 
void QuizGame::DrawQuestion() const {
    
   DrawTextEx(font, linkedQuestion[currentQuestion].c_str(), { 100, 390 }, 36.0f, 2.0f, Creamy);

    for (int i = 0; i < 4; i++) {
        Rectangle r = ChoiceRect(i);
        DrawRectangleRounded(r, 0.2f, 4, NiceBlue);
        string label = string(1, 'A' + i) + ". " + ChoiceText(currentQuestion, i);
        DrawTextEx(font, label.c_str(), { r.x + 20, r.y + 30 }, 28.0f, 2.0f, Creamy);
    }
}


int QuizGame::GetClickedChoice() const {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return -1;
    for (int i = 0; i < 4; i++) {
        if (CheckCollisionPointRec(GetMousePosition(), ChoiceRect(i))) return i;
    }
    return -1;
}

bool QuizGame::IsCorrect(int choice) const {
    return Trim(linkedRightAnswer[currentQuestion]) == Trim(ChoiceText(currentQuestion, choice));
}


void QuizGame::NextQuestion()        { currentQuestion++; }
bool QuizGame::IsFinished() const    { return currentQuestion >= (int)linkedQuestion.size(); }
int  QuizGame::Total() const         { return (int)linkedQuestion.size(); }
void QuizGame::NextQuestion()        { currentQuestion++; }
bool QuizGame::IsFinished() const    { return currentQuestion >= (int)linkedQuestion.size(); }
int  QuizGame::Total() const         { return (int)linkedQuestion.size(); }
