#include <iostream>
#include <string>

struct Type
{
    long long taille;
    long long alignement;
};

Type decrire(const std::string& nom)
{
    if (nom == "U8" || nom == "BOOL")
        return {1, 1};
    if (nom == "U16")
        return {2, 2};
    if (nom == "U32" || nom == "F32")
        return {4, 4};
    if (nom == "F64")
        return {8, 8};
    if (nom == "VEC3")
        return {12, 4};
    if (nom == "QUAT")
        return {16, 4};
    if (nom == "POSE")
        return {28, 4};
    return {0, 1};
}

// Premier multiple de alignement qui vaut au moins valeur.
long long arrondirAu(long long valeur, long long alignement)
{
    return (valeur + alignement - 1) / alignement * alignement;
}

int main()
{
    int champs = 0;
    if (!(std::cin >> champs))
        champs = 0;

    long long fin = 0, brut = 0, plusGrandAlignement = 1;
    for (int i = 1; i <= champs; ++i)
    {
        std::string nom;
        std::cin >> nom;
        const Type t = decrire(nom);

        // chaque champ commence au premier multiple de son alignement
        const long long decalage = arrondirAu(fin, t.alignement);
        std::cout << i << ' ' << nom << ' ' << decalage << '\n';

        fin = decalage + t.taille;
        brut += t.taille;
        if (t.alignement > plusGrandAlignement)
            plusGrandAlignement = t.alignement;
    }

    const long long structure = champs > 0 ? arrondirAu(fin, plusGrandAlignement) : 0;
    std::cout << "BRUT " << brut << '\n';
    std::cout << "STRUCTURE " << structure << '\n';
    std::cout << "DATAGRAMME " << structure + 28 << '\n'; // 8 octets UDP + 20 octets IP

    int lignes = 0;
    std::cin >> lignes;
    for (int i = 0; i < lignes; ++i)
    {
        long long personnes = 0, cadence = 0;
        std::cin >> personnes >> cadence;
        const long long octets = structure * personnes * cadence;
        const long long dixiemes = (octets * 10 + 512) / 1024; // en entiers
        std::cout << personnes << ' ' << cadence << ' ' << octets << ' '
                  << dixiemes / 10 << '.' << dixiemes % 10 << '\n';
    }
    return 0;
}
