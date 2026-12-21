#include <iostream>
#include <vector>

struct Pose
{
    long long x = 0, y = 0;
    int k = 0; // quarts de tour, sens inverse des aiguilles d'une montre
};

// Tourne (u, v) de k quarts de tour.
void tourner(long long u, long long v, int k, long long& x, long long& y)
{
    k = ((k % 4) + 4) % 4;
    if (k == 0) { x = u;  y = v; }
    if (k == 1) { x = -v; y = u; }
    if (k == 2) { x = -u; y = -v; }
    if (k == 3) { x = v;  y = -u; }
}

// A * B : position de A plus B tourne de A.k, angle A.k + B.k.
Pose composer(const Pose& a, const Pose& b)
{
    Pose r;
    tourner(b.x, b.y, a.k, r.x, r.y);
    r.x += a.x;
    r.y += a.y;
    r.k = (a.k + b.k) % 4;
    return r;
}

Pose inverse(const Pose& a)
{
    Pose r;
    r.k = (4 - a.k) % 4;
    tourner(-a.x, -a.y, r.k, r.x, r.y);
    return r;
}

int main()
{
    int nombreObjets = 0, images = 0;
    if (!(std::cin >> nombreObjets >> images))
        return 0;

    std::vector<Pose> objets(nombreObjets > 0 ? nombreObjets : 0);
    for (Pose& o : objets)
    {
        std::cin >> o.x >> o.y >> o.k;
        o.k = ((o.k % 4) + 4) % 4;
    }

    int tenu = -1; // indice de l'objet tenu, -1 si rien
    Pose attache;
    int boutonAvant = 0;
    int saisies = 0, ratees = 0;

    for (int t = 1; t <= images; ++t)
    {
        Pose paume;
        int bouton = 0;
        std::cin >> paume.x >> paume.y >> paume.k >> bouton;
        paume.k = ((paume.k % 4) + 4) % 4;

        bool rate = false;
        if (bouton == 1 && boutonAvant == 0)
        {
            // appui : l'objet le plus proche, a 150 mm au plus
            int meilleur = -1;
            long long meilleureDistance = 0;
            for (int j = 0; j < static_cast<int>(objets.size()); ++j)
            {
                const long long dx = objets[j].x - paume.x;
                const long long dy = objets[j].y - paume.y;
                const long long d2 = dx * dx + dy * dy;
                if (d2 <= 22500 && (meilleur < 0 || d2 < meilleureDistance))
                {
                    meilleur = j;
                    meilleureDistance = d2;
                }
            }
            if (meilleur >= 0)
            {
                tenu = meilleur;
                attache = composer(inverse(paume), objets[meilleur]); // une seule fois
                ++saisies;
            }
            else
            {
                rate = true;
                ++ratees;
            }
        }
        else if (bouton == 0 && boutonAvant == 1)
        {
            tenu = -1; // l'objet reste ou il est
        }
        boutonAvant = bouton;

        if (tenu >= 0)
        {
            objets[tenu] = composer(paume, attache);
            const Pose& o = objets[tenu];
            std::cout << t << " TIENT " << tenu + 1 << ' ' << o.x << ' ' << o.y << ' ' << o.k << '\n';
        }
        else if (rate)
        {
            std::cout << t << " RATE\n";
        }
        else
        {
            std::cout << t << " LIBRE\n";
        }
    }

    std::cout << "SAISIES " << saisies << '\n';
    std::cout << "RATEES " << ratees << '\n';
    for (std::size_t j = 0; j < objets.size(); ++j)
        std::cout << "OBJET " << j + 1 << ' ' << objets[j].x << ' ' << objets[j].y << ' '
                  << objets[j].k << '\n';
    return 0;
}
