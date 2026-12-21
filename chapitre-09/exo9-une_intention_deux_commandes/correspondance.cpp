#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Action
{
    std::string nom;
    std::string usage; // l'intention, jamais un bouton
};

// Rejoue les images d'une table et renvoie les lignes d'images.
std::vector<std::string> jouerTable(const std::vector<Action>& actions, int numero)
{
    // la table de correspondance : le seul endroit qui nomme des commandes
    int nombreUsages = 0;
    std::cin >> nombreUsages;
    std::map<std::string, std::string> table;
    for (int i = 0; i < nombreUsages; ++i)
    {
        std::string usage, commande;
        std::cin >> usage >> commande;
        table[usage] = commande;
    }

    std::cout << "TABLE " << numero << '\n';
    for (const Action& a : actions)
        if (table.count(a.usage) == 0)
            std::cout << "INACTIVE " << a.nom << '\n';

    int images = 0;
    std::cin >> images;
    std::vector<bool> avant(actions.size(), false); // rien n'est appuye avant la premiere image
    std::vector<std::string> lignes;

    for (int t = 1; t <= images; ++t)
    {
        int k = 0;
        std::cin >> k;
        std::set<std::string> tenues;
        for (int j = 0; j < k; ++j)
        {
            std::string commande;
            std::cin >> commande;
            tenues.insert(commande);
        }

        std::string ligne = std::to_string(t);
        bool aucune = true;
        for (std::size_t i = 0; i < actions.size(); ++i)
        {
            const auto lien = table.find(actions[i].usage);
            const bool appuyee = lien != table.end() && tenues.count(lien->second) > 0;
            if (appuyee && !avant[i])
            {
                ligne += " " + actions[i].nom;
                aucune = false;
            }
            avant[i] = appuyee;
        }
        if (aucune)
            ligne += " -";

        std::cout << ligne << '\n';
        lignes.push_back(ligne);
    }
    return lignes;
}

int main()
{
    int nombreActions = 0;
    if (!(std::cin >> nombreActions))
        return 0;

    // les actions sont declarees une seule fois, par leur intention
    std::vector<Action> actions(nombreActions > 0 ? nombreActions : 0);
    for (Action& a : actions)
        std::cin >> a.nom >> a.usage;

    const std::vector<std::string> premiere = jouerTable(actions, 1);
    const std::vector<std::string> seconde = jouerTable(actions, 2);

    std::cout << "IDENTIQUES " << (premiere == seconde ? "OUI" : "NON") << '\n';
    return 0;
}
