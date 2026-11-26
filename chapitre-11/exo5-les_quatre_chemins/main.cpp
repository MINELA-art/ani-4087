#include <iostream>
#include <string>

int main()
{
    int machines = 0;
    if (!(std::cin >> machines) || machines <= 0)
    {
        std::cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (int i = 1; i <= machines; ++i)
    {
        std::string demande, variable, loader, registre, liaison, carte;
        std::cin >> demande >> variable >> loader >> registre >> liaison >> carte;

        int chargees = 0;
        int liberees = 0;
        bool casque = false; // backend OpenXR avec une liaison reussie

        if (demande == "SIMULATEUR")
        {
            // regle 1 : aucun chemin n'est essaye
            std::cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        }
        else
        {
            bool bibliotheque = false; // une bibliotheque est chargee
            bool entree = false;       // elle a son point d'entree
            std::string chemin;

            // regle 2 : la variable d'environnement
            if (variable == "ABSENT")
            {
                std::cout << i << " VARIABLE IGNOREE\n";
            }
            else if (variable != "-")
            {
                std::cout << i << " VARIABLE CHARGEE\n";
                ++chargees;
                bibliotheque = true;
                entree = (variable == "BON");
                chemin = "VARIABLE";
            }

            // regle 3 : le loader standard, seulement si rien n'est charge
            if (!bibliotheque)
            {
                if (loader == "ABSENT" || loader == "-")
                {
                    std::cout << i << " LOADER ABSENT\n";
                }
                else
                {
                    std::cout << i << " LOADER CHARGE\n";
                    ++chargees;
                    bibliotheque = true;
                    entree = (loader == "BON");
                    chemin = "LOADER";
                }
            }

            // regle 4 : une bibliotheque sans point d'entree est liberee
            if (bibliotheque && !entree)
            {
                std::cout << i << " SANS_ENTREE\n";
                ++liberees;
                bibliotheque = false;
            }

            // regle 5 : la decouverte directe par le registre
            if (!entree)
            {
                std::cout << i << " DIRECT " << registre << '\n';
                if (registre == "NEGO_KO" || registre == "BON")
                {
                    ++chargees;
                    bibliotheque = true;
                    entree = (registre == "BON");
                    chemin = "DIRECT";
                }
            }

            // regle 6 : le backend
            if (!entree)
            {
                std::cout << i << " BACKEND INDISPONIBLE\n";
                if (bibliotheque)
                    ++liberees;
            }
            else
            {
                std::cout << i << " BACKEND OPENXR " << chemin << '\n';
                if (liaison == "NON")
                {
                    std::cout << i << " LIAISON ECHOUEE\n";
                    ++liberees;
                }
                else
                {
                    casque = true;
                }
            }
        }

        // regle 7 : on finit toujours sur un niveau
        if (casque)
            std::cout << i << " NIVEAU 1 CASQUE\n";
        else if (carte == "OUI")
            std::cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        else
            std::cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";

        // regle 8
        std::cout << i << " CHARGEES " << chargees << " LIBEREES " << liberees << '\n';
    }
    return 0;
}
