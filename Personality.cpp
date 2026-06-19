#include "Personality.h"
#include <iostream>

Personality::Personality(const std::string& type, const std::string& name,
                         const std::string& description,
                         const std::vector<std::string>& strengths,
                         const std::vector<std::string>& weaknesses)
    : type(type), name(name), description(description),
      strengths(strengths), weaknesses(weaknesses) {}

void Personality::display() const {
    std::cout << "\n  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║  Tipo: " << type << " - " << name;
    
    int padding = 33 - (int)name.size();
    for (int i = 0; i < padding; i++) std::cout << " ";
    std::cout << "║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n\n";

    std::cout << "  Descripcion:\n    " << description << "\n\n";

    std::cout << "  Fortalezas:\n";
    for (const auto& s : strengths)
        std::cout << "    + " << s << "\n";

    std::cout << "\n  Debilidades:\n";
    for (const auto& w : weaknesses)
        std::cout << "    - " << w << "\n";
}

void Personality::displayShort() const {
    std::cout << "  [" << type << "] " << name << "\n";
    std::cout << "      " << description << "\n";
}
