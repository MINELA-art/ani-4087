#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

struct Point
{
    long long x = 0, z = 0;
};

struct Mur
{
    Point a, b;
};

// Signe du produit vectoriel (b - a) x (c - a).
int orientation(const Point& a, const Point& b, const Point& c)
{
    const long long v = (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
    return (v > 0) - (v < 0);
}

// c est-il dans le rectangle de a et b ? (utile quand les trois points sont alignes)
bool surSegment(const Point& a, const Point& b, const Point& c)
{
    return std::min(a.x, b.x) <= c.x && c.x <= std::max(a.x, b.x) &&
           std::min(a.z, b.z) <= c.z && c.z <= std::max(a.z, b.z);
}

// Les segments [p1 p2] et [q1 q2] se coupent ou se touchent-ils, bouts compris ?
bool coupe(const Point& p1, const Point& p2, const Point& q1, const Point& q2)
{
    const int o1 = orientation(p1, p2, q1);
    const int o2 = orientation(p1, p2, q2);
    const int o3 = orientation(q1, q2, p1);
    const int o4 = orientation(q1, q2, p2);

    if (o1 != o2 && o3 != o4)
        return true;
    if (o1 == 0 && surSegment(p1, p2, q1))
        return true;
    if (o2 == 0 && surSegment(p1, p2, q2))
        return true;
    if (o3 == 0 && surSegment(q1, q2, p1))
        return true;
    if (o4 == 0 && surSegment(q1, q2, p2))
        return true;
    return false;
}

bool bloque(const Point& auditeur, const Point& cible, const std::vector<Mur>& murs)
{
    for (const Mur& m : murs)
        if (coupe(auditeur, cible, m.a, m.b))
            return true;
    return false;
}

int main()
{
    long long ecart = 0;
    Point source;
    if (!(std::cin >> ecart >> source.x >> source.z))
        return 0;

    int nombreMurs = 0;
    std::cin >> nombreMurs;
    std::vector<Mur> murs(nombreMurs > 0 ? nombreMurs : 0);
    for (Mur& m : murs)
        std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z;

    // trois cibles : la source, puis decalee en x, puis decalee en z
    const Point cibles[3] = {source, {source.x + ecart, source.z}, {source.x, source.z + ecart}};

    int positions = 0;
    std::cin >> positions;

    long long volumeUnAvant = 0, volumeTroisAvant = 0;
    long long sautUn = 0, sautTrois = 0;

    for (int i = 1; i <= positions; ++i)
    {
        Point auditeur;
        std::cin >> auditeur.x >> auditeur.z;

        int b3 = 0;
        for (const Point& c : cibles)
            if (bloque(auditeur, c, murs))
                ++b3;
        const int b1 = bloque(auditeur, cibles[0], murs) ? 1 : 0;

        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        const long long v3 = std::llround(1000.0 - 700.0 * b3 / 3.0);
        const long long c3 = 1000 - 300 * b3;

        if (i > 1)
        {
            sautUn = std::max(sautUn, std::llabs(v1 - volumeUnAvant));
            sautTrois = std::max(sautTrois, std::llabs(v3 - volumeTroisAvant));
        }
        volumeUnAvant = v1;
        volumeTroisAvant = v3;

        std::cout << i << " UN " << b1 << ' ' << v1 << ' ' << c1
                  << " TROIS " << b3 << ' ' << v3 << ' ' << c3 << '\n';
    }

    std::cout << "SAUT_MAX UN " << sautUn << " TROIS " << sautTrois << '\n';
    return 0;
}
