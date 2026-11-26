#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string lireLigne()
{
    std::string ligne;
    std::getline(std::cin, ligne);
    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();
    return ligne;
}

// Lit une ligne "X k n1 ... nk" et renvoie les k noms.
std::vector<std::string> lireNoms()
{
    std::istringstream flux(lireLigne());
    std::string lettre;
    int k = 0;
    flux >> lettre >> k;
    std::vector<std::string> noms;
    for (int i = 0; i < k; ++i)
    {
        std::string nom;
        flux >> nom;
        noms.push_back(nom);
    }
    return noms;
}

bool estSigneDeMot(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// Le nom est-il ecrit tel quel, et entier, dans le texte ?
bool apparait(const std::string& texte, const std::string& nom)
{
    if (nom.empty())
        return false;
    std::size_t pos = texte.find(nom);
    while (pos != std::string::npos)
    {
        const std::size_t apres = pos + nom.size();
        const bool debutLibre = (pos == 0) || !estSigneDeMot(texte[pos - 1]);
        const bool finLibre = (apres >= texte.size()) || !estSigneDeMot(texte[apres]);
        if (debutLibre && finLibre)
            return true;
        pos = texte.find(nom, pos + 1);
    }
    return false;
}

bool contientUnNom(const std::string& texte, const std::vector<std::string>& noms)
{
    for (const std::string& nom : noms)
        if (apparait(texte, nom))
            return true;
    return false;
}

int main()
{
    const std::vector<std::string> choix = lireNoms();  // C
    const std::vector<std::string> definis = lireNoms(); // D
    const std::string ligneN = lireLigne();
    const int nombre = ligneN.empty() ? 0 : std::stoi(ligneN);

    int decisions = 0;
    int fuites = 0;
    int definisFautifs = 0;

    for (int l = 1; l <= nombre; ++l)
    {
        const std::string ligne = lireLigne();
        const std::size_t espace = ligne.find(' ');
        const std::string zone = ligne.substr(0, espace);
        const std::string texte = (espace == std::string::npos) ? "" : ligne.substr(espace + 1);

        // une ligne de commentaire ne compte jamais
        std::size_t p = 0;
        while (p < texte.size() && texte[p] == ' ')
            ++p;
        if (texte.compare(p, 2, "//") == 0)
            continue;

        const bool aChoix = contientUnNom(texte, choix);
        const bool aDefini = contientUnNom(texte, definis);

        if (aChoix && zone == "INIT")
            ++decisions;
        if (aChoix && (zone == "BOUCLE" || zone == "SCENE"))
        {
            std::cout << "FUITE " << l << ' ' << zone << '\n';
            ++fuites;
        }
        if (aDefini && zone != "FABRIQUE")
        {
            std::cout << "DEFINI " << l << ' ' << zone << '\n';
            ++definisFautifs;
        }
    }

    std::cout << "DECISIONS " << decisions << '\n';
    std::cout << "FUITES " << fuites << '\n';
    std::cout << "DEFINIS " << definisFautifs << '\n';
    if (fuites == 0 && definisFautifs == 0)
        std::cout << "ABSTRACTION TENUE\n";
    else
        std::cout << "ABSTRACTION FUIT\n";
    return 0;
}
