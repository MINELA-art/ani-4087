#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Liaison
{
    std::string usage;
    std::string main;
    std::string commande;
};

// La table du simulateur, usage par usage.
const Liaison TABLE[13] = {
    {"SELECT", "DROITE", "SOURIS_G"},     {"GRAB", "DROITE", "SOURIS_D"},
    {"MENU", "GAUCHE", "TAB"},            {"MOVE", "GAUCHE", "FLECHES"},
    {"AIM_POSE", "DROITE", "AUCUNE"},     {"GRIP_POSE", "DROITE", "AUCUNE"},
    {"HAPTIC", "DROITE", "AUCUNE"},       {"SELECT_LEFT", "GAUCHE", "SOURIS_M"},
    {"GRAB_LEFT", "GAUCHE", "MAJ_G"},     {"AIM_POSE_LEFT", "GAUCHE", "AUCUNE"},
    {"GRIP_POSE_LEFT", "GAUCHE", "AUCUNE"}, {"HAPTIC_LEFT", "GAUCHE", "AUCUNE"},
    {"MOVE_RIGHT", "DROITE", "IJKL"}};

Liaison chercher(const std::string& usage)
{
    for (const Liaison& l : TABLE)
        if (l.usage == usage)
            return l;
    return {usage, "DROITE", "AUCUNE"};
}

// Un manche a deux axes : droite moins gauche, haut moins bas.
std::string manche(const std::set<std::string>& tenues, const std::string& droite,
                   const std::string& gauche, const std::string& haut, const std::string& bas)
{
    const int x = static_cast<int>(tenues.count(droite)) - static_cast<int>(tenues.count(gauche));
    const int y = static_cast<int>(tenues.count(haut)) - static_cast<int>(tenues.count(bas));
    return std::to_string(x) + "," + std::to_string(y);
}

int main()
{
    int nombreActions = 0, images = 0;
    if (!(std::cin >> nombreActions >> images))
        return 0;

    std::vector<std::string> noms;
    std::vector<Liaison> liaisons;
    int droite = 0, gauche = 0;

    for (int i = 0; i < nombreActions; ++i)
    {
        std::string nom, usage;
        std::cin >> nom >> usage;
        const Liaison l = chercher(usage);
        noms.push_back(nom);
        liaisons.push_back(l);
        if (l.main == "DROITE")
            ++droite;
        else
            ++gauche;
        std::cout << nom << ' ' << l.main << ' ' << l.commande << '\n';
    }

    const std::set<std::string> lettresTete = {"Z", "Q", "S", "D", "W", "A"};
    int imagesTete = 0;

    for (int t = 1; t <= images; ++t)
    {
        int k = 0;
        std::cin >> k;
        std::set<std::string> tenues;
        bool teteBouge = false;
        for (int j = 0; j < k; ++j)
        {
            std::string commande;
            std::cin >> commande;
            tenues.insert(commande);
            if (lettresTete.count(commande) > 0)
                teteBouge = true; // ZQSD bougent la tete, pas une action
        }
        if (teteBouge)
            ++imagesTete;

        std::cout << t;
        for (const Liaison& l : liaisons)
        {
            std::string valeur;
            if (l.commande == "AUCUNE")
                valeur = "-"; // poses et vibration ne se lisent pas ici
            else if (l.commande == "FLECHES")
                valeur = manche(tenues, "F_DROITE", "F_GAUCHE", "F_HAUT", "F_BAS");
            else if (l.commande == "IJKL")
                valeur = manche(tenues, "L", "J", "I", "K");
            else
                valeur = tenues.count(l.commande) > 0 ? "1" : "0";
            std::cout << ' ' << valeur;
        }
        std::cout << '\n';
    }

    std::cout << "DROITE " << droite << '\n';
    std::cout << "GAUCHE " << gauche << '\n';
    std::cout << "TETE " << imagesTete << '\n';
    return 0;
}
