#include <iostream>
#include <string>
#include <vector>

struct Reglage
{
    std::string nom;
    bool ecrit = false;
    bool env = false;
    bool lit = false;
    bool getenv = false;
};

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        return 0;

    std::vector<Reglage> reglages; // dans l'ordre de premiere apparition

    for (int i = 0; i < nombre; ++i)
    {
        std::string nom, action;
        std::cin >> nom >> action;

        std::size_t indice = reglages.size();
        for (std::size_t r = 0; r < reglages.size(); ++r)
            if (reglages[r].nom == nom)
                indice = r;
        if (indice == reglages.size())
        {
            Reglage nouveau;
            nouveau.nom = nom;
            reglages.push_back(nouveau);
        }

        Reglage& reglage = reglages[indice];
        if (action == "ECRIT")
            reglage.ecrit = true;
        else if (action == "ENV")
            reglage.env = true;
        else if (action == "LIT")
            reglage.lit = true;
        else if (action == "GETENV")
            reglage.getenv = true;
        // DECLARE n'est pas une ecriture : rien a retenir
    }

    int menus = 0;
    for (const Reglage& reglage : reglages)
    {
        std::string classe;
        if (reglage.getenv)
            classe = "CACHE";
        else if (!reglage.lit)
            classe = "FANTOME";
        else if (!reglage.ecrit && !reglage.env)
            classe = "CONSTANTE";
        else
            classe = "MENU";

        if (classe == "MENU")
            ++menus;
        std::cout << reglage.nom << ' ' << classe << '\n';
    }

    std::cout << "MENU " << menus << " SUR " << reglages.size() << '\n';
    return 0;
}
