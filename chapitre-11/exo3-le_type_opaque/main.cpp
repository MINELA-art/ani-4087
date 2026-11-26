#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

bool finitPar(const std::string& texte, const std::string& fin)
{
    return texte.size() >= fin.size() &&
           texte.compare(texte.size() - fin.size(), fin.size(), fin) == 0;
}

int main()
{
    int nombreExternes = 0;
    if (!(std::cin >> nombreExternes))
        return 0;
    std::set<std::string> externes;
    for (int i = 0; i < nombreExternes; ++i)
    {
        std::string nom;
        std::cin >> nom;
        externes.insert(nom);
    }

    int nombreFichiers = 0;
    std::cin >> nombreFichiers;
    std::vector<std::string> ordre;                         // fichiers dans l'ordre de l'entree
    std::map<std::string, std::vector<std::string>> inclut; // inclusions de chaque fichier

    for (int i = 0; i < nombreFichiers; ++i)
    {
        std::string nom;
        int k = 0;
        std::cin >> nom >> k;
        std::vector<std::string> liste;
        for (int j = 0; j < k; ++j)
        {
            std::string inclus;
            std::cin >> inclus;
            liste.push_back(inclus);
        }
        ordre.push_back(nom);
        inclut[nom] = liste;
    }

    int touchees = 0;
    int unites = 0;

    for (const std::string& unite : ordre)
    {
        if (!finitPar(unite, ".cpp"))
            continue;
        ++unites;

        // parcours par niveaux, en retenant qui a fait rencontrer qui
        std::set<std::string> vus = {unite};
        std::map<std::string, std::string> parent;
        std::vector<std::string> niveau = {unite};
        std::string trouve;

        while (!niveau.empty() && trouve.empty())
        {
            std::vector<std::string> suivant;
            for (const std::string& fichier : niveau)
            {
                if (!trouve.empty())
                    break;
                if (inclut.count(fichier) == 0)
                    continue; // en-tete du systeme ou externe : n'inclut rien

                for (const std::string& inclus : inclut[fichier])
                {
                    if (vus.count(inclus) > 0)
                        continue;
                    vus.insert(inclus);
                    parent[inclus] = fichier;

                    if (externes.count(inclus) > 0)
                    {
                        trouve = inclus;
                        break;
                    }
                    suivant.push_back(inclus);
                }
            }
            niveau = suivant;
        }

        if (trouve.empty())
        {
            std::cout << unite << " NON\n";
            continue;
        }

        // on remonte de l'en-tete externe jusqu'a l'unite
        std::vector<std::string> chemin;
        std::string courant = trouve;
        while (courant != unite)
        {
            chemin.push_back(courant);
            courant = parent[courant];
        }
        chemin.push_back(unite);

        std::cout << unite << " OUI ";
        for (std::size_t i = chemin.size(); i > 0; --i)
        {
            std::cout << chemin[i - 1];
            if (i > 1)
                std::cout << '>';
        }
        std::cout << '\n';
        ++touchees;
    }

    std::cout << "TOUCHEES " << touchees << " SUR " << unites << '\n';
    return 0;
}
