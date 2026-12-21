#include <iostream>

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        nombre = 0;

    // recepteur SANS : applique tout
    long long numeroSans = 0, positionSans = 0;
    // recepteur AVEC : jette les paquets plus anciens que le dernier applique
    long long numeroAvec = 0, positionAvec = 0;
    bool premier = true;

    long long bondsSans = 0, bondsAvec = 0, reculSans = 0, reculAvec = 0;
    long long plusGrandRecu = 0;
    int desordre = 0, jetes = 0;

    for (int i = 1; i <= nombre; ++i)
    {
        long long n = 0, x = 0;
        std::cin >> n >> x;

        if (!premier && n < plusGrandRecu)
            ++desordre; // compare au plus grand numero recu, pas au precedent

        // SANS
        if (!premier)
        {
            if (n < numeroSans)
                ++bondsSans;
            if (positionSans - x > reculSans)
                reculSans = positionSans - x;
        }
        numeroSans = n;
        positionSans = x;

        // AVEC
        bool jete = false;
        if (premier)
        {
            numeroAvec = n;
            positionAvec = x;
        }
        else if (n < numeroAvec)
        {
            jete = true;
            ++jetes;
        }
        else
        {
            if (positionAvec - x > reculAvec)
                reculAvec = positionAvec - x;
            numeroAvec = n; // un numero egal s'applique
            positionAvec = x;
        }

        if (premier || n > plusGrandRecu)
            plusGrandRecu = n;
        premier = false;

        std::cout << i << ' ' << n << " SANS " << x << " AVEC ";
        if (jete)
            std::cout << "JETE\n";
        else
            std::cout << positionAvec << '\n';
    }

    std::cout << "BONDS SANS " << bondsSans << " AVEC " << bondsAvec << '\n';
    std::cout << "RECUL_MAX SANS " << reculSans << " AVEC " << reculAvec << '\n';
    std::cout << "DESORDRE " << desordre << " SUR " << (nombre > 0 ? nombre : 0) << '\n';
    std::cout << "JETES " << jetes << '\n';
    return 0;
}
