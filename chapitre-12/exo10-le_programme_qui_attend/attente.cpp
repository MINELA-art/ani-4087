#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Valeur a la place (n - 1) / 2 de la colonne triee.
long long mediane(std::vector<long long> colonne)
{
    if (colonne.empty())
        return 0;
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

int main()
{
    long long budget = 0;
    int series = 0;
    if (!(std::cin >> budget >> series) || series <= 0)
    {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int s = 0; s < series; ++s)
    {
        std::string nom;
        int n = 0;
        std::cin >> nom >> n;

        std::vector<long long> carte, processeur, intervalle;
        for (int k = 0; k < n; ++k)
        {
            long long g = 0, c = 0, i = 0;
            std::cin >> g >> c >> i;
            carte.push_back(g);
            processeur.push_back(c);
            intervalle.push_back(i);
        }

        const long long g = mediane(carte);
        const long long c = mediane(processeur);
        const long long i = mediane(intervalle);
        const long long cadence = (i > 0) ? 1000000 / i : 0;

        // un temps est grand quand deux fois sa mediane depasse le budget
        const bool carteGrande = 2 * g > budget;
        const bool processeurGrand = 2 * c > budget;

        std::string verdict;
        if (carteGrande && processeurGrand)
            verdict = "LES_DEUX";
        else if (carteGrande)
            verdict = "CARTE";
        else if (processeurGrand)
            verdict = "PROCESSEUR";
        else if (i > budget)
            verdict = "ATTENTE"; // personne ne travaille, et pourtant c'est lent
        else
            verdict = "DANS_LE_BUDGET";

        std::cout << nom << " GPU " << g << " CPU " << c << " INTERVALLE " << i
                  << " CADENCE " << cadence << ' ' << verdict << '\n';
    }
    return 0;
}
