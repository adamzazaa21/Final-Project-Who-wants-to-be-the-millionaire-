#include "raylib.h"
#include <string>
#include <vector>
using namespace std;
extern const Color NiceBlue;
extern const Color Creamy;
extern const Color DarkBlue;
class QuizGame {
public:
    QuizGame(Font font);

    bool Load();                        
    void Reset();                       

    void DrawQuestion() const;         
    int  GetClickedChoice() const;      1
    bool IsCorrect(int choice) const;   

    void NextQuestion();
    bool IsFinished() const;            
    int  Total() const;

private:
    static vector<string> ReadLines(const string& filename);
    static string Trim(const string& s);
    static Rectangle ChoiceRect(int i);

    string ChoiceText(int q, int i) const;

    Font font;
    int currentQuestion;

    vector<string> questions;
    vector<string> choices;
    vector<string> answers;

    vector<string> linkedQuestion;
    vector<string> linkedChoiceA, linkedChoiceB, linkedChoiceC, linkedChoiceD;
    vector<string> linkedRightAnswer;
};
