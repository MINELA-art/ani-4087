#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Point
{
    long long x = 0, y = 0, z = 0;
};

// Passe un point du repere de la tete au repere de la salle :
// on tourne (x, z) du lacet, puis on ajoute la position de la tete.
Point versSalle(const Point& local, const Point& tete, int k)
{
    Point p;
    p.y = local.y;
    if (k == 0) { p.x = local.x;  p.z = local.z; }
    if (k == 1) { p.x = local.z;  p.z = -local.x; }
    if (k == 2) { p.x = -local.x; p.z = -local.z; }
    if (k == 3) { p.x = -local.z; p.z = local.x; }
    p.x += tete.x;
    p.y += tete.y;
    p.z += tete.z;
    return p;
}

// Objet le plus proche du point, a 150 mm au plus ; 0 s'il n'y en a aucun.
int plusProche(const Point& main, const std::vector<Point>& objets)
{
    int meilleur = 0;
    long long meilleureDistance = 0;
    for (std::size_t j = 0; j < objets.size(); ++j)
    {
        const long long dx = objets[j].x - main.x;
        const long long dy = objets[j].y - main.y;
        const long long dz = objets[j].z - main.z;
        const long long d2 = dx * dx + dy * dy + dz * dz;
        if (d2 <= 22500 && (meilleur == 0 || d2 < meilleureDistance))
        {
            meilleur = static_cast<int>(j) + 1;
            meilleureDistance = d2;
        }
    }
    return meilleur;
}

void afficher(const std::string& nom, const Point& p)
{
    std::cout << nom << ' ' << p.x << ' ' << p.y << ' ' << p.z << '\n';
}

int main()
{
    int nombreTetes = 0, nombreObjets = 0;
    if (!(std::cin >> nombreTetes >> nombreObjets))
        return 0;

    std::vector<Point> tetes(nombreTetes > 0 ? nombreTetes : 0);
    std::vector<int> lacets(tetes.size());
    for (std::size_t h = 0; h < tetes.size(); ++h)
    {
        std::cin >> tetes[h].x >> tetes[h].y >> tetes[h].z >> lacets[h];
        lacets[h] = ((lacets[h] % 4) + 4) % 4;
    }

    std::vector<Point> objets(nombreObjets > 0 ? nombreObjets : 0);
    for (Point& o : objets)
        std::cin >> o.x >> o.y >> o.z;

    // poses dans le repere de la tete ; la main gauche change le signe de x AVANT la rotation
    const Point paumeDroite = {180, -300, -250};
    const Point viseeDroite = {180, -250, -400};
    const Point paumeGauche = {-180, -300, -250};
    const Point viseeGauche = {-180, -250, -400};

    for (std::size_t h = 0; h < tetes.size(); ++h)
    {
        const Point pd = versSalle(paumeDroite, tetes[h], lacets[h]);
        const Point vd = versSalle(viseeDroite, tetes[h], lacets[h]);
        const Point pg = versSalle(paumeGauche, tetes[h], lacets[h]);
        const Point vg = versSalle(viseeGauche, tetes[h], lacets[h]);

        std::cout << "TETE " << h + 1 << '\n';
        afficher("PAUME D", pd);
        afficher("VISEE D", vd);
        afficher("PAUME G", pg);
        afficher("VISEE G", vg);

        const int parPaume = plusProche(pd, objets);
        const int parVisee = plusProche(vd, objets);
        std::cout << "SAISIE PAUME " << (parPaume ? std::to_string(parPaume) : "AUCUNE") << '\n';
        std::cout << "SAISIE VISEE " << (parVisee ? std::to_string(parVisee) : "AUCUNE") << '\n';
    }

    // la rotation ne change pas les distances : l'ecart est le meme pour toutes les tetes
    const double dx = static_cast<double>(viseeDroite.x - paumeDroite.x);
    const double dy = static_cast<double>(viseeDroite.y - paumeDroite.y);
    const double dz = static_cast<double>(viseeDroite.z - paumeDroite.z);
    std::cout << "ECART " << std::llround(std::sqrt(dx * dx + dy * dy + dz * dz)) << '\n';
    return 0;
}
