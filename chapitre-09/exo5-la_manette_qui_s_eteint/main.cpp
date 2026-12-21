#include <iostream>
#include <string>

int main()
{
    int images = 0;
    if (!(std::cin >> images))
        images = 0;

    std::string signes;
    if (images > 0)
        std::cin >> signes;

    int current = 0;
    bool tenuAvec = false, tenuSans = false;
    bool parTerre = false; // version SANS : l'objet est tombe
    int prisesAvec = 0, prisesSans = 0, chutes = 0, coinces = 0, differences = 0;

    for (int t = 1; t <= images; ++t)
    {
        const char signe = signes[static_cast<std::size_t>(t - 1)];
        const int active = (signe == 'x') ? 0 : 1;
        const int nouveau = (signe == '1') ? 1 : 0;
        const int changed = (nouveau != current) ? 1 : 0; // calcule meme pendant la coupure
        current = nouveau;

        // version AVEC : rien ne change quand l'action est inactive
        if (active == 1)
        {
            if (current == 1 && changed == 1)
            {
                tenuAvec = true;
                ++prisesAvec;
            }
            else if (current == 0 && changed == 1)
            {
                tenuAvec = false;
            }
        }

        // version SANS : meme regle, sans le test de active
        if (current == 1 && changed == 1 && !parTerre)
        {
            tenuSans = true;
            ++prisesSans;
        }
        else if (current == 0 && changed == 1)
        {
            if (tenuSans && active == 0)
            {
                parTerre = true; // l'objet tenu tombe : plus aucune prise ensuite
                ++chutes;
            }
            tenuSans = false;
        }

        if (signe == '0' && tenuAvec)
            ++coinces; // main ouverte, objet encore tenu
        if (tenuAvec != tenuSans)
            ++differences;

        std::cout << t << ' ' << (tenuAvec ? "TENU" : "LIBRE") << ' '
                  << (tenuSans ? "TENU" : "LIBRE") << '\n';
    }

    std::cout << "PRISES AVEC " << prisesAvec << '\n';
    std::cout << "PRISES SANS " << prisesSans << '\n';
    std::cout << "CHUTES SANS " << chutes << '\n';
    std::cout << "COINCES AVEC " << coinces << '\n';
    std::cout << "DIFFERENCES " << differences << '\n';
    return 0;
}
