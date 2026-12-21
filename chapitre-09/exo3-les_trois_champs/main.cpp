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

    int current = 0; // avant l'image 1
    int appuis = 0, relaches = 0, fauxRelaches = 0, tenues = 0;

    for (int t = 1; t <= images; ++t)
    {
        const char signe = signes[static_cast<std::size_t>(t - 1)];

        const int active = (signe == 'x') ? 0 : 1;
        const int nouveau = (signe == '1') ? 1 : 0; // une action inactive vaut toujours 0
        const int changed = (nouveau != current) ? 1 : 0;
        current = nouveau;

        if (current == 1 && changed == 1)
            ++appuis;
        if (current == 0 && changed == 1)
        {
            ++relaches;
            if (active == 0)
                ++fauxRelaches; // la manette s'est eteinte, ce n'est pas un vrai relachement
        }
        if (current == 1)
            ++tenues;

        std::cout << t << ' ' << current << ' ' << changed << ' ' << active << '\n';
    }

    std::cout << "APPUIS " << appuis << '\n';
    std::cout << "RELACHES " << relaches << '\n';
    std::cout << "FAUX RELACHES " << fauxRelaches << '\n';
    std::cout << "TENUES " << tenues << '\n';
    return 0;
}
