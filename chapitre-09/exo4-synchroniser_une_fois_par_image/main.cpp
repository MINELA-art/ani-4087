#include <iostream>

int main()
{
    int images = 0;
    if (!(std::cin >> images))
        images = 0;

    int current = 0, changed = 0, active = 0;
    int pAvant = 0;
    int appuisReels = 0, saisies = 0, refusees = 0;

    for (int t = 1; t <= images; ++t)
    {
        int p = 0, appels = 0, focus = 0;
        std::cin >> p >> appels >> focus;

        for (int i = 0; i < appels; ++i)
        {
            if (focus == 0)
            {
                ++refusees; // sans le focus, l'appel ne change rien
                continue;
            }
            changed = (p != current) ? 1 : 0;
            current = p;
            active = 1;
        }

        // on lit l'etat apres les synchronisations de l'image
        const bool saisit = current == 1 && changed == 1;
        if (saisit)
            ++saisies;
        if (p == 1 && pAvant == 0)
            ++appuisReels;
        pAvant = p;

        std::cout << t << ' ' << current << ' ' << changed << ' ' << active << ' '
                  << (saisit ? "SAISIT" : "-") << '\n';
    }

    std::cout << "APPUIS REELS " << appuisReels << '\n';
    std::cout << "SAISIES " << saisies << '\n';
    std::cout << "SYNC REFUSEES " << refusees << '\n';
    return 0;
}
