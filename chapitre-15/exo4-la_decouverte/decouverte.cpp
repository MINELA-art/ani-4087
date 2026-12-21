#include <iostream>
#include <string>
#include <vector>

struct Hote
{
    std::string ip;
    std::string code;
    long long derniere = 0; // instant de la derniere balise recue
};

int main()
{
    long long delai = 0;
    int nombre = 0;
    if (!(std::cin >> delai >> nombre))
        return 0;

    std::vector<Hote> liste;
    int arrivees = 0, partis = 0;

    for (int i = 0; i < nombre; ++i)
    {
        long long t = 0;
        std::string type;
        std::cin >> t >> type;

        // personne n'annonce son depart : on retire les hotes silencieux trop longtemps
        std::vector<Hote> restants;
        for (const Hote& h : liste)
        {
            if (t - h.derniere > delai)
            {
                std::cout << t << " PARTI " << h.ip << ' ' << h.code << '\n';
                ++partis;
            }
            else
            {
                restants.push_back(h);
            }
        }
        liste = restants;

        if (type == "BALISE")
        {
            std::string ip, code;
            std::cin >> ip >> code;

            bool connu = false;
            for (Hote& h : liste)
            {
                if (h.ip == ip && h.code == code) // un hote = une adresse ET un code
                {
                    h.derniere = t;
                    connu = true;
                }
            }
            if (!connu)
            {
                liste.push_back({ip, code, t});
                ++arrivees;
            }
        }
        else if (type == "LISTE")
        {
            if (liste.empty())
                std::cout << t << " VIDE\n";
            for (const Hote& h : liste)
                std::cout << t << " HOTE " << h.ip << ' ' << h.code << ' ' << t - h.derniere << '\n';
        }
    }

    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << '\n';
    return 0;
}
