#include "Quiz.h"
#include <iostream>
#include <string>
#include <limits>


void printWelcome() {
    std::cout << "\n";
    std::cout << "  ==========================================\n";
    std::cout << "        PERSONALITY TYPES PROGRAM\n";
    std::cout << "           Basado en el sistema MBTI\n";
    std::cout << "  ==========================================\n\n";
}

void printMenu(const std::string& userName) {
    std::cout << "\n  Hola, " << userName << "! Que deseas hacer?\n\n";
    std::cout << "  1. Tomar el quiz\n";
    std::cout << "  2. Ver historial de resultados\n";
    std::cout << "  3. Ver los 16 tipos de personalidad\n";
    std::cout << "  4. Salir\n";
}

int main() {
    printWelcome();

    std::string userName;
    std::cout << "  Ingresa tu nombre: ";
    std::getline(std::cin, userName);
    if (userName.empty()) userName = "Usuario";

    // Crear e inicializar el quiz
    Quiz quiz(userName);
    if (!quiz.initialize("data/questions.txt", "data/personalities.txt")) {
        std::cerr << "\n  Error: no se pudieron cargar los archivos de datos.\n";
        std::cerr << "  Asegurate de que la carpeta 'data' existe con los archivos:\n";
        std::cerr << "    - data/questions.txt\n";
        std::cerr << "    - data/personalities.txt\n\n";
        return 1;
    }

    int option = 0;
    do {
        printMenu(userName);
        std::cout << "\n  Elige una opcion (1-4): ";

        while (!(std::cin >> option) || option < 1 || option > 4) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  Opcion invalida. Intenta de nuevo (1-4): ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (option) {
            case 1: quiz.run();          break;
            case 2: quiz.showHistory();  break;
            case 3: quiz.showAllTypes(); break;
            case 4:
                std::cout << "\n  Hasta luego, " << userName << "!\n\n";
                break;
        }
    } while (option != 4);

    return 0;
}