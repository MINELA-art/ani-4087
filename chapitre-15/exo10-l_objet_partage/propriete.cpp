#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message
{
    long long arrivee = 0;
    long long id = 0;
    std::string action;
};

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        nombre = 0;

    std::vector<Message> messages;
    for (int i = 0; i < nombre; ++i)
    {
        long long t = 0, latence = 0;
        Message m;
        std::cin >> t >> m.id >> m.action >> latence;
        m.arrivee = t + latence; // seul l'ordre d'arrivee chez l'hote compte
        messages.push_back(m);
    }

    // tri stable : a arrivee egale, l'ordre de l'entree est garde
    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& a, const Message& b) { return a.arrivee < b.arrivee; });

    long long proprietaire = 0; // 0 : l'objet est libre, il appartient a l'hote
    int accordes = 0, refuses = 0, ignores = 0;

    for (const Message& m : messages)
    {
        std::string resultat;
        if (m.action == "PRENDRE")
        {
            if (proprietaire == 0)
            {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            }
            else
            {
                resultat = "REFUSE";
                ++refuses;
            }
        }
        else
        {
            if (proprietaire == m.id && m.id != 0)
            {
                proprietaire = 0;
                resultat = "RENDU";
            }
            else
            {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << ' ' << m.id << ' ' << m.action << ' ' << resultat << '\n';
    }

    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores << '\n';
    std::cout << "PROPRIETAIRE " << proprietaire << '\n';
    return 0;
}
