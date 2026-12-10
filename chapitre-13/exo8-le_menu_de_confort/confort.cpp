#include <iostream>
#include <string>
#include <vector>
#include <cctype>

bool parseInteger(const std::string& value, int& parsed) {
    if (value.empty()) return false;
    long long result = 0;
    for (char c : value) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
        result = result * 10 + (c - '0');
        if (result > 2147483647LL) return false;
    }
    parsed = static_cast<int>(result);
    return true;
}

int main() {
    int n;
    if (!(std::cin >> n)) return 0;

    std::string deplacement = "teleportation";
    std::string rotation = "crans";
    int angle = 30;
    std::string vignettage = "modere";
    int vitesse = 2500;
    bool chosenDeplacement = false, chosenRotation = false, chosenAngle = false;
    bool chosenVignettage = false, chosenVitesse = false;
    std::vector<std::string> refused, unknown;

    for (int i = 0; i < n; ++i) {
        std::string key, value;
        std::cin >> key >> value;
        if (key == "deplacement") {
            if (value == "teleportation" || value == "continu") {
                deplacement = value;
                chosenDeplacement = true;
            } else refused.push_back(key);
        } else if (key == "rotation") {
            if (value == "crans" || value == "continue") {
                rotation = value;
                chosenRotation = true;
            } else refused.push_back(key);
        } else if (key == "angle") {
            int parsed;
            if (parseInteger(value, parsed)) {
                if (parsed >= 15 && parsed <= 90) {
                    angle = parsed;
                    chosenAngle = true;
                } else refused.push_back(key);
            } else refused.push_back(key);
        } else if (key == "vignettage") {
            if (value == "aucun" || value == "leger" || value == "modere" || value == "fort") {
                vignettage = value;
                chosenVignettage = true;
            } else refused.push_back(key);
        } else if (key == "vitesse") {
            int parsed;
            if (parseInteger(value, parsed)) {
                if (parsed >= 1000 && parsed <= 3000) {
                    vitesse = parsed;
                    chosenVitesse = true;
                } else refused.push_back(key);
            } else refused.push_back(key);
        } else {
            unknown.push_back(key);
        }
    }

    std::cout << "deplacement " << deplacement << (chosenDeplacement ? " CHOISI\n" : " DEFAUT\n");
    std::cout << "rotation " << rotation << (chosenRotation ? " CHOISI\n" : " DEFAUT\n");
    std::cout << "angle " << angle << (chosenAngle ? " CHOISI\n" : " DEFAUT\n");
    std::cout << "vignettage " << vignettage << (chosenVignettage ? " CHOISI\n" : " DEFAUT\n");
    std::cout << "vitesse " << vitesse << (chosenVitesse ? " CHOISI\n" : " DEFAUT\n");
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";
    if (refused.empty()) std::cout << "REFUSES AUCUN\n";
    else {
        std::cout << "REFUSES";
        for (const std::string& key : refused) std::cout << " " << key;
        std::cout << "\n";
    }
    if (unknown.empty()) std::cout << "INCONNUES AUCUNE\n";
    else {
        std::cout << "INCONNUES";
        for (const std::string& key : unknown) std::cout << " " << key;
        std::cout << "\n";
    }
}
