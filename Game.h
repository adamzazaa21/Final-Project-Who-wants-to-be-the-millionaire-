#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>

using namespace std;

class Question {
public:
    Question(const std::string& text, const std::string& a, const std::string& b, const std::string& c, const std::string& d, int correct) {
        this->text = text;
        this->correct = correct;
        choices[0] = a;
        choices[1] = b;
        choices[2] = c;
        choices[3] = d;
    }

    const string& GetText() const {
        return text;
    }
    const string& GetChoice(int i) const {
        return choices[i];
    }
    int GetCorrect() const {
        return correct;
    }

private:
    string text;
    string choices[4];
    int correct;
};


class QuizGame {
public:
    bool Load(const string& questionsFile, const string& choicesFile, const string& answersFile);
    void Start(int count); // shuffle, pick `count` questions, reset score

    const Question& Current() const {
        return deck[index];
    }

    bool Answer(int choice); // true if correct (also adds to score)
    
    void Next() {
        index++;
    }

    bool IsFinished() const {
        return index >= (int)deck.size();
    }

    int GetIndex() const {
        return index;
    }

    int GetScore() const {
        return score;
    }

    int Total() const {
        return (int)deck.size();
    }

private:
    vector<string> ReadLines(const string& filename);
    string Trim(const string& s);

    vector<Question> pool; // the answer pool of questions
    vector<Question> deck; // the questions of the current game
    int index = 0;
    int score = 0;
};

#endif
