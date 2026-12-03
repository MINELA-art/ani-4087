#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Poste
{
    std::string nom;
    long long cout = 0;
};

int main()
{
    long long tout = 0;
    int nombre = 0;
    if (!(std::cin >> tout >> nombre))
        return 0;

    std::vector<Poste> postes;
    for (int i = 0; i < nombre; ++i)
    {
        Poste p;
        long long coupe = 0;
        std::cin >> p.nom >> coupe;
        p.cout = tout - coupe; // peut etre negatif
        postes.push_back(p);
    }

    // du plus cher au moins cher ; a cout egal, l'ordre de l'entree est garde
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste& a, const Poste& b) { return a.cout > b.cout; });

    long long total = 0;
    for (std::size_t r = 0; r < postes.size(); ++r)
    {
        std::cout << r + 1 << ' ' << postes[r].nom << ' ' << postes[r].cout << '\n';
        total += postes[r].cout;
    }

    std::cout << "TOTAL " << total << '\n';
    std::cout << "RESTE " << tout - total << '\n';
    return 0;
}
