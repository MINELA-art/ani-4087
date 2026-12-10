#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Person {
    std::string name;
    std::vector<int> order;
};

int main() {
    int p, c;
    if (!(std::cin >> p >> c)) return 0;
    if (p == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<std::string> names(c);
    for (std::string& name : names) std::cin >> name;

    std::vector<Person> people(p);
    std::vector<std::vector<int>> scores(p, std::vector<int>(c));
    std::vector<std::vector<int>> rankings(p);

    for (int i = 0; i < p; ++i) {
        std::cin >> people[i].name;
        people[i].order.resize(c);
        for (int j = 0; j < c; ++j) {
            std::string config;
            int note;
            std::cin >> config >> note;
            int index = 0;
            while (index < c && names[index] != config) ++index;
            scores[i][index] = note;
        }

        rankings[i].resize(c);
        for (int j = 0; j < c; ++j) rankings[i][j] = j;
        std::sort(rankings[i].begin(), rankings[i].end(), [&](int a, int b) {
            if (scores[i][a] != scores[i][b]) return scores[i][a] > scores[i][b];
            return a < b;
        });

        std::cout << people[i].name;
        for (int index : rankings[i]) std::cout << " " << names[index];
        std::cout << "\n";
    }

    bool identical = true;
    for (int i = 1; i < p; ++i)
        if (rankings[i] != rankings[0]) identical = false;
    std::cout << "IDENTIQUES " << (identical ? "OUI" : "NON") << "\n";

    for (int j = 0; j < c; ++j) {
        long long sum = 0;
        for (int i = 0; i < p; ++i) sum += scores[i][j];
        std::cout << "MOYENNE " << names[j] << " " << (sum * 10 / p) << "\n";
    }

    for (int rank = 0; rank < c; ++rank) {
        long long sum = 0;
        for (int i = 0; i < p; ++i) sum += scores[i][rankings[i][rank]];
        std::cout << "PASSAGE " << rank + 1 << " " << (sum * 10 / p) << "\n";
    }

    int first = -1, second = -1;
    for (int j = 0; j < c; ++j) {
        bool allFirst = true, allSecond = true;
        for (int i = 0; i < p; ++i) {
            if (rankings[i][0] != j) allFirst = false;
            if (rankings[i][1] != j) allSecond = false;
        }
        if (allFirst) first = j;
        if (allSecond) second = j;
    }
    if (first >= 0) std::cout << "PREMIER_PARTOUT " << names[first] << "\n";
    else std::cout << "PREMIER_PARTOUT AUCUNE\n";
    if (second >= 0) std::cout << "SECOND_PARTOUT " << names[second] << "\n";
    else std::cout << "SECOND_PARTOUT AUCUNE\n";
}
