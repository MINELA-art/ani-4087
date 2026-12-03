#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre) || nombre <= 0)
    {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    // une colonne par compteur : g, c, o, e, l
    std::vector<long long> colonnes[5];
    for (int i = 0; i < nombre; ++i)
    {
        for (int k = 0; k < 5; ++k)
        {
            long long valeur = 0;
            std::cin >> valeur;
            colonnes[k].push_back(valeur);
        }
    }

    const std::string noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    long long medianes[5] = {0, 0, 0, 0, 0};

    for (int k = 0; k < 5; ++k)
    {
        // chaque colonne se trie seule
        std::sort(colonnes[k].begin(), colonnes[k].end());
        medianes[k] = colonnes[k][static_cast<std::size_t>((nombre - 1) / 2)];
        const long long maximum = colonnes[k].back();
        std::cout << noms[k] << " MEDIANE " << medianes[k] << " MAX " << maximum << '\n';
    }

    // on compare les medianes des deux temps, pas leurs maximums
    if (medianes[0] > medianes[1])
        std::cout << "LIMITE CARTE\n";
    else if (medianes[1] > medianes[0])
        std::cout << "LIMITE PROCESSEUR\n";
    else
        std::cout << "LIMITE EGALITE\n";
    return 0;
}
