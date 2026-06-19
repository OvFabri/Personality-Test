#pragma once
#include <string>
#include <vector>

class Personality {
private:
    std::string type;         
    std::string name;         
    std::string description;
    std::vector<std::string> strengths;
    std::vector<std::string> weaknesses;

public:
    Personality(const std::string& type, const std::string& name,
                const std::string& description,
                const std::vector<std::string>& strengths,
                const std::vector<std::string>& weaknesses);

    void display() const;
    void displayShort() const;

    std::string getType() const { return type; }
    std::string getName() const { return name; }
};
