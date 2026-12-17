#include <iostream>
#include <fstream>
#include <string>
#include "raylib.h"
#include "Game.h"
#include "Buttons.h"
#include <cstdlib>   // rand, srand
#include <ctime>     // time
using namespace std;


/* Helper functions suggested by ChatGPT to read and trim lines from a file when prompted how to read a text file in C++ and 
trim whitespace from each line. The ReadLines function reads lines from a file and trims whitespace using the Trim function.
The Trim function removes leading and trailing whitespace characters from a string.*/

// this trims the whitespace from the beginning and end of the string parameter
string QuizGame::Trim(const string& str) {
    size_t a = str.find_first_not_of(" \t\r\n");
    if (a == string::npos) {
        return "";
    }
    size_t b = str.find_last_not_of(" \t\r\n");
    return str.substr(a, b - a + 1);
}

// ReadLines is useful to read the txt files and store them into a vector, then it returns this vector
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

bool QuizGame::Load(const string& questionsFile, const string& choicesFile, const string& answersFile) {
    
    srand(time(0)); 

    vector<string> QuestionsFileVector = ReadLines(questionsFile);
    vector<string> ChoicesFileVector   = ReadLines(choicesFile);
    vector<string> AnswersFileVector   = ReadLines(answersFile);
    
    pool.clear(); // clears the questions in pool so it doesn't add the same question

    /* these conditionals just checks if the files are loaded and if the number of each question 
    and its choices are correct so there wouldn't be much mistakes */

    if (QuestionsFileVector.empty()) {
        cout << "Error: no questions loaded." << endl;
        return false;
    }
    if (ChoicesFileVector.size() != QuestionsFileVector.size() * 4) {
        cout << "Error: expected " << QuestionsFileVector.size() * 4 << " choices, found " << ChoicesFileVector.size() << "." << endl;
        return false;
    }
    if (AnswersFileVector.size() != QuestionsFileVector.size()) {
        cout << "Error: expected " << QuestionsFileVector.size() << " answers, found " << AnswersFileVector.size() << "." << endl;
        return false;
    }

    /* this loops through the question's vector to access all question we have in the questions file */
    for (unsigned int i = 0; i < QuestionsFileVector.size(); i++) { 
        int correct = -1; // the default value of the correct answer
        for (int c = 0; c < 4; c++) {
            if (ChoicesFileVector[i * 4 + c] == AnswersFileVector[i]) correct = c; // finds the correct answer from the 4 choices
        }
        if (correct == -1) { // in case there is no correct answer
            cout << "Warning: answer of question " << i + 1 << " is not among its choices. Skipped." << endl;
            continue;
        }
        
        // add the 4 choices pool into the pool vector
        pool.push_back(Question(QuestionsFileVector[i], ChoicesFileVector[i * 4], ChoicesFileVector[i * 4 + 1], ChoicesFileVector[i * 4 + 2], ChoicesFileVector[i * 4 + 3], correct));
    }
    return !pool.empty();
}

void QuizGame::Start(int count) {

    deck = pool; // copy all questions

    // shuffle: swap each card with a random one at or before it
    for (int i = (int)deck.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1); // random number from 0 to i
        swap(deck[i], deck[j]);
    }

    if ((int)deck.size() > count) deck.erase(deck.begin() + count, deck.end());
    index = 0;
    score = 0;
}

bool QuizGame::Answer(int choice) {
    bool correct = (choice == deck[index].GetCorrect());
    if (correct) score++;
    return correct;
}
