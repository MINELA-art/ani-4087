#include <iostream>
#include <string>
#include <vector>

struct Groupe
{
    std::string maillage;
    std::string materiau;
    long long nombre = 0;
};

int main()
{
    long long yeux = 1, maxInstances = 1, coutOrdre = 0;
    if (!(std::cin >> yeux >> maxInstances >> coutOrdre))
        return 0;

    int nombre = 0;
    std::cin >> nombre;

    // groupes dans l'ordre d'apparition de leur premier objet
    std::vector<Groupe> groupes;
    for (int i = 0; i < nombre; ++i)
    {
        std::string maillage, materiau;
        std::cin >> maillage >> materiau;

        bool trouve = false;
        for (Groupe& g : groupes)
        {
            if (g.maillage == maillage && g.materiau == materiau)
            {
                ++g.nombre;
                trouve = true;
            }
        }
        if (!trouve)
            groupes.push_back({maillage, materiau, 1});
    }

    long long sommePaquets = 0;
    if (groupes.empty())
        std::cout << "AUCUN GROUPE\n";
    for (const Groupe& g : groupes)
    {
        // n / M arrondi a l'entier superieur
        const long long paquets = (g.nombre + maxInstances - 1) / maxInstances;
        sommePaquets += paquets;
        std::cout << "GROUPE " << g.maillage << ' ' << g.materiau << ' ' << g.nombre
                  << " ORDRES " << paquets << '\n';
    }

    const long long unParUn = yeux * nombre;      // un ordre par objet et par oeil
    const long long instancie = yeux * sommePaquets;
    const long long cpuUnParUn = unParUn * coutOrdre;
    const long long cpuInstancie = instancie * coutOrdre;

    std::cout << "UN_PAR_UN " << unParUn << " CPU " << cpuUnParUn << '\n';
    std::cout << "INSTANCIE " << instancie << " CPU " << cpuInstancie << '\n';
    std::cout << "GAIN " << cpuUnParUn - cpuInstancie << '\n';
    return 0;
}
