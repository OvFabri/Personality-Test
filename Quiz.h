#pragma once
#include "Question.h"
#include "Personality.h"
#include <vector>
#include <map>
#include <string>

class Quiz {
private:
    std::string userName;
    std::vector<Question>    questions;
    std::vector<Personality> personalities;

    // Puntos por cada lado de cada dimension
    // E vs I, N vs S, T vs F, J vs P
    std::map<char, int> scores;

    bool loadQuestions(const std::string& filename);
    bool loadPersonalities(const std::string& filename);

    std::string calculateType() const;
    void saveResult(const std::string& result) const;

    // Helpers de UI
    static void printSeparator();
    static void printTitle(const std::string& title);
    static char getValidAnswer();
    static int  getValidMenuOption(int min, int max);

    // Parseo de archivos
    static std::vector<std::string> splitLine(const std::string& line, char delimiter);

public:
    explicit Quiz(const std::string& userName);

    bool initialize(const std::string& questionsFile,
                    const std::string& personalitiesFile);

    void run();          // Ejecutar el quiz
    void showHistory() const;
    void showAllTypes() const;
};
