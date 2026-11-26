#include <iostream>
#include <string>
#include <vector>

bool contient(const std::vector<std::string>& liste, const std::string& nom)
{
    for (const std::string& n : liste)
        if (n == nom)
            return true;
    return false;
}

std::vector<std::string> lireListe()
{
    int nombre = 0;
    std::vector<std::string> liste;
    if (!(std::cin >> nombre))
        return liste;
    for (int i = 0; i < nombre; ++i)
    {
        std::string nom;
        std::cin >> nom;
        liste.push_back(nom);
    }
    return liste;
}

int main()
{
    const std::vector<std::string> casque = lireListe();     // liste A
    const std::vector<std::string> simulateur = lireListe(); // liste B

    // noms differents des deux listes reunies
    std::vector<std::string> reunis;
    for (const std::string& n : casque)
        if (!contient(reunis, n))
            reunis.push_back(n);
    for (const std::string& n : simulateur)
        if (!contient(reunis, n))
            reunis.push_back(n);

    int deux = 0;
    for (const std::string& n : reunis)
        if (contient(casque, n) && contient(simulateur, n))
            ++deux;

    std::cout << "DEUX " << deux << '\n';

    std::vector<std::string> dejaAffiches;
    for (const std::string& n : casque)
    {
        if (!contient(simulateur, n) && !contient(dejaAffiches, n))
        {
            std::cout << "SEUL_A " << n << '\n';
            dejaAffiches.push_back(n);
        }
    }
    for (const std::string& n : simulateur)
    {
        if (!contient(casque, n) && !contient(dejaAffiches, n))
        {
            std::cout << "SEUL_B " << n << '\n';
            dejaAffiches.push_back(n);
        }
    }

    const int total = static_cast<int>(reunis.size());
    std::cout << "DIFFERENTES " << total - deux << " SUR " << total << '\n';
    return 0;
}
