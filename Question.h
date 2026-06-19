#pragma once
#include <string>

class Question {
private:
    std::string text;
    std::string optionA;
    std::string optionB;
    char dimension;

public:
    Question(const std::string& text, const std::string& optionA,
             const std::string& optionB, char dimension);

    void display(int number) const;

    std::string getText()    const { return text; }
    std::string getOptionA() const { return optionA; }
    std::string getOptionB() const { return optionB; }
    char getDimension()      const { return dimension; }
};