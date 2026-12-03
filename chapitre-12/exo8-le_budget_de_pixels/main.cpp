#include <iostream>
#include <string>
#include <vector>

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre) || nombre <= 0)
    {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<std::string> noms;
    std::vector<long long> debits;

    for (int i = 0; i < nombre; ++i)
    {
        std::string nom;
        long long w = 0, h = 0, images = 0, frequence = 0;
        std::cin >> nom >> w >> h >> images >> frequence;

        // un casque rend une image par oeil a chaque rafraichissement
        const long long debit = w * h * images * frequence;
        noms.push_back(nom);
        debits.push_back(debit);
        std::cout << nom << " DEBIT " << debit << '\n';
    }

    std::size_t plusGourmand = 0;
    for (std::size_t i = 0; i < debits.size(); ++i)
    {
        // compare a la PREMIERE configuration
        const long long rapport = (debits[0] == 0) ? 0 : debits[i] * 100 / debits[0];
        std::cout << "RAPPORT " << noms[i] << ' ' << rapport << '\n';
        if (debits[i] > debits[plusGourmand])
            plusGourmand = i; // strictement plus grand : la premiere reste en cas d'egalite
    }

    std::cout << "PLUS_GOURMAND " << noms[plusGourmand] << '\n';
    return 0;
}
