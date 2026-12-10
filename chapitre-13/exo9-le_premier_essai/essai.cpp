#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <tuple>

struct Segment {
    int start, end;
    std::string genre, risk;
};

int main() {
    int duration, n;
    if (!(std::cin >> duration >> n)) return 0;

    std::vector<Segment> segments;
    std::vector<std::pair<int, std::string>> signs;
    std::vector<std::tuple<int, std::string, std::string>> movements;

    for (int i = 0; i < n; ++i) {
        int t;
        std::string type, genre;
        std::cin >> t >> type >> genre;
        if (type == "MOUVEMENT") {
            movements.push_back({t, genre, ""});
        } else {
            signs.push_back({t, genre});
        }
    }
    std::sort(movements.begin(), movements.end());

    for (size_t i = 0; i < movements.size(); ++i) {
        int start = std::get<0>(movements[i]);
        int end = (i + 1 < movements.size()) ? std::get<0>(movements[i + 1]) : duration;
        const std::string& genre = std::get<1>(movements[i]);
        std::string risk = "NUL";
        if (genre == "CONSTANTE") risk = "FAIBLE";
        else if (genre == "ACCELERE" || genre == "VERTICAL") risk = "FORT";
        else if (genre == "ROTATION" || genre == "SUBI") risk = "TRES_FORT";
        segments.push_back({start, end, genre, risk});
    }

    if (segments.empty()) std::cout << "SEGMENT AUCUN\n";
    else {
        for (const Segment& segment : segments)
            std::cout << "SEGMENT " << segment.start << " " << segment.end
                      << " " << segment.genre << " " << segment.risk << "\n";
    }

    int firstSign = duration;
    std::string signGenre;
    if (!signs.empty()) {
        std::sort(signs.begin(), signs.end());
        firstSign = signs[0].first;
        signGenre = signs[0].second;
        std::cout << "PREMIER_SIGNE " << firstSign << " " << signGenre << "\n";
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }

    std::cout << "ARRET " << firstSign << "\n";
    int conflict = 0;
    for (const Segment& segment : segments) {
        if (segment.risk != "FORT" && segment.risk != "TRES_FORT") continue;
        int overlapStart = segment.start;
        int overlapEnd = segment.end < firstSign ? segment.end : firstSign;
        if (overlapEnd > overlapStart) conflict += overlapEnd - overlapStart;
    }
    std::cout << "CONFLIT " << conflict << "\n";
    std::cout << "DE_TROP " << duration - firstSign << "\n";
}
