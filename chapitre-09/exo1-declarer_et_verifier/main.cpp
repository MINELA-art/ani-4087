#include <iostream>
#include <string>
#include <vector>

// Numero de chaque usage, dans l'ordre de l'enumeration.
int numeroUsage(const std::string& usage)
{
    const std::string usages[13] = {
        "SELECT", "GRAB", "MENU", "MOVE", "AIM_POSE", "GRIP_POSE", "HAPTIC",
        "SELECT_LEFT", "GRAB_LEFT", "AIM_POSE_LEFT", "GRIP_POSE_LEFT", "HAPTIC_LEFT", "MOVE_RIGHT"};
    for (int i = 0; i < 13; ++i)
        if (usages[i] == usage)
            return i;
    return -1;
}

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        nombre = 0;

    std::vector<std::string> noms; // le handle h designe noms[h - 1]
    bool attache = false;
    long long attachees = 0;
    int nomsEnDouble = 0;

    for (int i = 0; i < nombre; ++i)
    {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree")
        {
            std::string nom, type, usage;
            std::cin >> nom >> type >> usage;

            // le nom ne sert qu'au journal : un nom repete garde son propre handle
            for (const std::string& n : noms)
            {
                if (n == nom)
                {
                    ++nomsEnDouble;
                    break;
                }
            }
            noms.push_back(nom);
            std::cout << "ACTION " << noms.size() << ' ' << nom << ' ' << type << ' '
                      << numeroUsage(usage) << '\n';
        }
        else if (ordre == "attache")
        {
            if (attache)
            {
                std::cout << "ATTACHE REFUSE\n"; // un seul jeu, attache une seule fois
            }
            else
            {
                attache = true;
                attachees = static_cast<long long>(noms.size());
                std::cout << "ATTACHE " << attachees << '\n';
            }
        }
        else if (ordre == "lit")
        {
            long long h = 0;
            std::cin >> h;
            const long long declarees = static_cast<long long>(noms.size());

            if (h == 0 || h > declarees)
                std::cout << "LIT " << h << " INVALIDE\n";
            else if (!attache || h > attachees)
                std::cout << "LIT " << h << " INCONNUE\n"; // la session ne la connait pas
            else
                std::cout << "LIT " << h << ' ' << noms[static_cast<std::size_t>(h - 1)] << '\n';
        }
    }

    std::cout << "ACTIONS " << noms.size() << '\n';
    std::cout << "ATTACHEES " << attachees << '\n';
    std::cout << "NOMS EN DOUBLE " << nomsEnDouble << '\n';
    return 0;
}
