#include <iostream>
#include <string>
#include <vector>

// Enleve un '\r' final (fichier venu de Windows).
std::string nettoyer(std::string ligne)
{
    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();
    return ligne;
}

bool estSigneDeNom(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

bool estSigneIdentifiant(char c)
{
    return (c >= 'a' && c <= 'z') || estSigneDeNom(c);
}

// Cherche les noms NK_... suivis tout de suite d'un '='.
void chercherVariables(const std::string& ligne, std::vector<std::string>& variables)
{
    std::size_t debut = ligne.find("NK_");
    while (debut != std::string::npos)
    {
        // le nom doit commencer ici, pas au milieu d'un autre mot
        const bool collee = debut > 0 && estSigneIdentifiant(ligne[debut - 1]);

        std::size_t fin = debut + 3;
        while (fin < ligne.size() && estSigneDeNom(ligne[fin]))
            ++fin;

        const bool auMoinsUnSigne = fin > debut + 3;
        const bool suiviDeEgal = fin < ligne.size() && ligne[fin] == '=';

        if (!collee && auMoinsUnSigne && suiviDeEgal)
        {
            const std::string nom = ligne.substr(debut, fin - debut);
            bool dejaVue = false;
            for (const std::string& v : variables)
                if (v == nom)
                    dejaVue = true;
            if (!dejaVue)
                variables.push_back(nom);
        }

        debut = ligne.find("NK_", debut + 1);
    }
}

int main()
{
    std::string ligne;
    if (!std::getline(std::cin, ligne))
        return 0;
    const int nombre = std::stoi(nettoyer(ligne));

    int entete = 0;
    bool dansEntete = true;
    std::vector<std::string> variables;

    for (int i = 0; i < nombre; ++i)
    {
        if (!std::getline(std::cin, ligne))
            break;
        if (!dansEntete)
            continue; // tout ce qui suit l'en-tete est ignore

        ligne = nettoyer(ligne);

        // on ote les espaces et les tabulations du debut
        std::size_t p = 0;
        while (p < ligne.size() && (ligne[p] == ' ' || ligne[p] == '\t'))
            ++p;

        if (ligne.compare(p, 2, "//") == 0)
        {
            ++entete;
            chercherVariables(ligne, variables);
        }
        else
        {
            dansEntete = false; // ligne de code ou ligne vide
        }
    }

    const int ignorees = nombre > 0 ? nombre - entete : 0;
    const int part = nombre > 0 ? 100 * entete / nombre : 0;

    std::cout << "ENTETE " << entete << '\n';
    std::cout << "IGNOREES " << ignorees << '\n';
    if (variables.empty())
        std::cout << "VARIABLE AUCUNE\n";
    for (const std::string& v : variables)
        std::cout << "VARIABLE " << v << '\n';
    std::cout << "PART " << part << '\n';
    return 0;
}
