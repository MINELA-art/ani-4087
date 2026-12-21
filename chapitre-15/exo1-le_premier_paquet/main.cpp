#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// Relit quatre octets, le premier etant le plus significatif.
std::uint32_t lire32(const std::vector<std::uint32_t>& octets, std::size_t debut)
{
    std::uint32_t valeur = 0;
    for (std::size_t i = 0; i < 4; ++i)
        valeur = (valeur << 8) | octets[debut + i];
    return valeur;
}

int main()
{
    unsigned long long moi = 0;
    if (!(std::cin >> moi))
        return 0;

    int nombre = 0;
    std::cin >> nombre;

    int recus = 0, soi = 0, invalides = 0;

    for (int i = 1; i <= nombre; ++i)
    {
        int taille = 0;
        std::cin >> taille;

        std::vector<std::uint32_t> octets;
        for (int j = 0; j < taille; ++j)
        {
            std::string hexa;
            std::cin >> hexa;
            octets.push_back(static_cast<std::uint32_t>(std::stoul(hexa, nullptr, 16)));
        }

        if (taille != 8)
        {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }

        const std::uint32_t id = lire32(octets, 0);
        const std::uint32_t compteur = lire32(octets, 4);

        if (id == moi)
        {
            std::cout << i << " SOI\n"; // notre propre envoi, revenu par la diffusion
            ++soi;
            continue;
        }

        std::cout << i << ' ' << id << ' ' << compteur << '\n';
        ++recus;
    }

    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << '\n';
    return 0;
}
