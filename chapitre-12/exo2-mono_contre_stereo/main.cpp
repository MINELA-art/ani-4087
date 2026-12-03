#include <iostream>
#include <string>
#include <vector>

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        nombre = 0;

    long long mono = 0;
    long long stereo = 0;
    std::vector<std::string> doublent;

    for (int i = 0; i < nombre; ++i)
    {
        std::string nom;
        long long coutTache = 0;
        char point = 'U';
        std::cin >> nom >> coutTache >> point;

        mono += coutTache;
        if (point == 'V')
        {
            stereo += 2 * coutTache; // une fois par oeil
            doublent.push_back(nom);
        }
        else
        {
            stereo += coutTache; // une seule fois par trame
        }
    }

    const long long naif = 2 * mono; // toute la trame dans la boucle des yeux

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    if (mono == 0)
        std::cout << "RAPPORT AUCUN\n";
    else
        std::cout << "RAPPORT " << stereo * 100 / mono << '\n';
    std::cout << "NAIF " << naif << '\n';
    std::cout << "ECONOMIE " << naif - stereo << '\n';

    std::cout << "DOUBLENT";
    if (doublent.empty())
        std::cout << " AUCUN";
    for (const std::string& nom : doublent)
        std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
