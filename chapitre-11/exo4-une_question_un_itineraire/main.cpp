#include <iostream>
#include <string>

std::string lireLigne()
{
    std::string ligne;
    std::getline(std::cin, ligne);
    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();
    return ligne;
}

int main()
{
    const std::string premiere = lireLigne();
    if (premiere.empty())
        return 0;
    const int machines = std::stoi(premiere);

    for (int i = 1; i <= machines; ++i)
    {
        const std::string registre = lireLigne();
        const int nombreLignes = std::stoi(lireLigne());

        // le texte du manifeste : chaque ligne suivie d'un saut de ligne
        std::string texte;
        for (int l = 0; l < nombreLignes; ++l)
            texte += lireLigne() + "\n";

        if (registre == "-")
        {
            std::cout << i << " REGISTRE AUCUN\n";
            continue;
        }

        std::cout << i << " MANIFESTE " << registre << '\n';

        if (nombreLignes == -1)
        {
            std::cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }

        // simple scan de texte, sans lecteur JSON
        const std::string cle = "\"library_path\"";
        const std::size_t posCle = texte.find(cle);
        if (posCle == std::string::npos)
        {
            std::cout << i << " ECHEC CLE\n";
            continue;
        }

        const std::size_t posDeuxPoints = texte.find(':', posCle + cle.size());
        if (posDeuxPoints == std::string::npos)
        {
            std::cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }

        const std::size_t guillemet1 = texte.find('"', posDeuxPoints + 1);
        const std::size_t guillemet2 =
            (guillemet1 == std::string::npos) ? std::string::npos : texte.find('"', guillemet1 + 1);
        if (guillemet2 == std::string::npos)
        {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        // on saute un antislash quand le signe suivant est aussi un antislash
        const std::string brut = texte.substr(guillemet1 + 1, guillemet2 - guillemet1 - 1);
        std::string valeur;
        for (std::size_t c = 0; c < brut.size(); ++c)
        {
            if (brut[c] == '\\' && c + 1 < brut.size() && brut[c + 1] == '\\')
                continue;
            valeur += brut[c];
        }

        if (valeur.empty())
        {
            std::cout << i << " ECHEC VIDE\n";
            continue;
        }

        std::cout << i << " VALEUR " << valeur << '\n';

        const bool absolue = (valeur.size() >= 2 && valeur[1] == ':') ||
                             valeur[0] == '\\' || valeur[0] == '/';
        if (absolue)
        {
            std::cout << i << " ABSOLU\n";
            std::cout << i << " CHARGE " << valeur << '\n';
        }
        else
        {
            // dossier du manifeste, jusqu'a son dernier separateur compris
            const std::size_t separateur = registre.find_last_of("\\/");
            const std::string dossier = registre.substr(0, separateur + 1);
            std::cout << i << " RELATIF\n";
            std::cout << i << " CHARGE " << dossier << valeur << '\n';
        }
    }
    return 0;
}
