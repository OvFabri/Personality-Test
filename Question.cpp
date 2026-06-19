#include "Question.h"
#include <iostream>

Question::Question(const std::string& text, const std::string& optionA,
                   const std::string& optionB, char dimension)
    : text(text), optionA(optionA), optionB(optionB), dimension(dimension) {}

void Question::display(int number) const {
    std::cout << "\n  Pregunta " << number << ": " << text << "\n";
    std::cout << "  A) " << optionA << "\n";
    std::cout << "  B) " << optionB << "\n";
}