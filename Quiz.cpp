#include "Quiz.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <limits>

Quiz::Quiz(const std::string& userName) : userName(userName) {
    scores['E'] = 0;
    scores['I'] = 0;
    scores['N'] = 0;
    scores['S'] = 0;
    scores['T'] = 0;
    scores['F'] = 0;
    scores['J'] = 0;
    scores['P'] = 0;
}


void Quiz::printSeparator() {
    std::cout << "\n  ==========================================\n";
}

void Quiz::printTitle(const std::string& title) {
    printSeparator();
    int totalWidth = 42;
    int padding = (totalWidth - (int)title.size()) / 2;
    std::cout << "  ";
    for (int i = 0; i < padding; i++) std::cout << " ";
    std::cout << title << "\n";
    printSeparator();
}

char Quiz::getValidAnswer() {
    char answer;
    while (true) {
        std::cout << "  Tu respuesta (A/B): ";
        std::cin >> answer;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        answer = toupper(answer);
        if (answer == 'A' || answer == 'B') return answer;
        std::cout << "  Opcion invalida. Por favor ingresa A o B.\n";
    }
}

int Quiz::getValidMenuOption(int min, int max) {
    int option;
    while (true) {
        std::cout << "\n  Elige una opcion (" << min << "-" << max << "): ";
        if (std::cin >> option && option >= min && option <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return option;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Opcion invalida. Intenta de nuevo.\n";
    }
}

std::vector<std::string> Quiz::splitLine(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream stream(line);
    while (std::getline(stream, token, delimiter))
        tokens.push_back(token);
    return tokens;
}

bool Quiz::loadQuestions(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "  Error: no se pudo abrir " << filename << "\n";
        return false;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        auto parts = splitLine(line, '|');
        if (parts.size() < 4) continue;
        char dim = parts[0][0];
        questions.emplace_back(parts[1], parts[2], parts[3], dim);
    }
    return !questions.empty();
}

bool Quiz::loadPersonalities(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "  Error: no se pudo abrir " << filename << "\n";
        return false;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        auto parts = splitLine(line, '|');
        if (parts.size() < 5) continue;
        auto strengths  = splitLine(parts[3], ',');
        auto weaknesses = splitLine(parts[4], ',');
        for (auto& s : strengths)  if (!s.empty() && s[0] == ' ') s = s.substr(1);
        for (auto& w : weaknesses) if (!w.empty() && w[0] == ' ') w = w.substr(1);
        personalities.emplace_back(parts[0], parts[1], parts[2], strengths, weaknesses);
    }
    return !personalities.empty();
}

bool Quiz::initialize(const std::string& questionsFile,
                      const std::string& personalitiesFile) {
    return loadQuestions(questionsFile) && loadPersonalities(personalitiesFile);
}

std::string Quiz::calculateType() const {
    std::string type = "";
    type += (scores.at('E') >= scores.at('I')) ? "E" : "I";
    type += (scores.at('N') >= scores.at('S')) ? "N" : "S";
    type += (scores.at('T') >= scores.at('F')) ? "T" : "F";
    type += (scores.at('J') >= scores.at('P')) ? "J" : "P";
    return type;
}

void Quiz::saveResult(const std::string& result) const {
    std::ofstream file("data/history.txt", std::ios::app);
    if (!file.is_open()) return;
    time_t now = time(nullptr);
    char dateStr[20];
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d %H:%M", localtime(&now));
    file << dateStr << " | " << userName << " | " << result << "\n";
}

void Quiz::run() {

    for (auto& kv : scores) kv.second = 0;

    printTitle("INICIANDO EL QUIZ");
    std::cout << "\n  Responde cada pregunta con A o B.\n";
    std::cout << "  No hay respuestas correctas o incorrectas.\n";
    std::cout << "  Se honesto/a para obtener un resultado preciso.\n";

    std::map<char, std::pair<char,char>> dimMap = {
        {'E', {'E','I'}},
        {'S', {'S','N'}},
        {'T', {'T','F'}},
        {'J', {'J','P'}}
    };

    int questionNumber = 1;
    for (const auto& q : questions) {
        q.display(questionNumber++);
        char answer = getValidAnswer();

        char dim = q.getDimension();
        auto sides = dimMap[dim];
        if (answer == 'A')
            scores[sides.first]++;
        else
            scores[sides.second]++;
    }

    std::string resultType = calculateType();

    printTitle("TU RESULTADO");

    bool found = false;
    for (const auto& p : personalities) {
        if (p.getType() == resultType) {
            p.display();
            found = true;
            break;
        }
    }
    if (!found)
        std::cout << "  Tipo: " << resultType << " (descripcion no disponible)\n";

    std::cout << "\n  Desglose de tu puntaje:\n";
    std::cout << "    E(" << scores.at('E') << ") vs I(" << scores.at('I') << ")   ";
    std::cout << "N(" << scores.at('N') << ") vs S(" << scores.at('S') << ")   ";
    std::cout << "T(" << scores.at('T') << ") vs F(" << scores.at('F') << ")   ";
    std::cout << "J(" << scores.at('J') << ") vs P(" << scores.at('P') << ")\n";

    saveResult(resultType);
    std::cout << "\n  Resultado guardado en el historial.\n";
}

void Quiz::showHistory() const {
    printTitle("HISTORIAL DE RESULTADOS");
    std::ifstream file("data/history.txt");
    if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) {
        std::cout << "\n  No hay resultados guardados todavia.\n";
        return;
    }
    std::string line;
    int count = 1;
    while (std::getline(file, line))
        if (!line.empty())
            std::cout << "  " << count++ << ". " << line << "\n";
}

void Quiz::showAllTypes() const {
    printTitle("LOS 16 TIPOS DE PERSONALIDAD");
    for (int i = 0; i < (int)personalities.size(); i++) {
        std::cout << "\n  " << (i+1) << ". ";
        personalities[i].displayShort();
    }
    std::cout << "\n  Ingresa el numero de un tipo para ver detalles (0 para volver): ";
    int choice = getValidMenuOption(0, (int)personalities.size());
    if (choice > 0)
        personalities[choice - 1].display();
}
