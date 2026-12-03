#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    long long budget = 0, largeurClasse = 1;
    int nombre = 0;
    if (!(std::cin >> budget >> largeurClasse >> nombre) || nombre <= 0)
    {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    if (largeurClasse <= 0)
        largeurClasse = 1;

    std::vector<long long> temps(nombre);
    long long somme = 0;
    for (long long& t : temps)
    {
        std::cin >> t;
        somme += t;
    }

    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());

    long long horsBudget = 0;
    for (long long t : temps)
        if (t > budget) // une image egale au budget n'est pas hors budget
            ++horsBudget;

    std::cout << "MOYENNE " << somme / nombre << '\n';
    std::cout << "MEDIANE " << tries[static_cast<std::size_t>((nombre - 1) / 2)] << '\n';
    std::cout << "MAX " << tries.back() << '\n';
    std::cout << "HORS_BUDGET " << horsBudget << '\n';
    std::cout << "POUR_MILLE " << horsBudget * 1000 / nombre << '\n';

    // histogramme : classes vides comprises, jusqu'a celle du maximum
    const long long premiere = (tries.front() / largeurClasse) * largeurClasse;
    for (long long debut = premiere; debut <= tries.back(); debut += largeurClasse)
    {
        long long compte = 0;
        for (long long t : temps)
            if (t >= debut && t < debut + largeurClasse)
                ++compte;
        std::cout << "HISTO " << debut << ' ' << compte << '\n';
    }

    // plus longue suite d'images hors budget consecutives
    int meilleureLongueur = 0, meilleurDebut = 0;
    int longueur = 0;
    for (int i = 0; i < nombre; ++i)
    {
        if (temps[i] > budget)
        {
            ++longueur;
            if (longueur > meilleureLongueur)
            {
                meilleureLongueur = longueur;
                meilleurDebut = i - longueur + 2; // numero a partir de 1
            }
        }
        else
        {
            longueur = 0;
        }
    }

    if (meilleureLongueur == 0)
        std::cout << "SERIE 0\n";
    else
        std::cout << "SERIE " << meilleureLongueur << " DEBUT " << meilleurDebut << '\n';
    return 0;
}
