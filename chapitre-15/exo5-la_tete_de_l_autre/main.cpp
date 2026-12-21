#include <cmath>
#include <iostream>
#include <string>

const double PI = 3.14159265358979323846;

struct Vec
{
    double x = 0, y = 0, z = 0;
};

struct Quat
{
    double x = 0, y = 0, z = 0, w = 1;
};

Vec vectoriel(const Vec& p, const Vec& q)
{
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

// v' = v + 2w c1 + 2 c2, avec c1 = u x v et c2 = u x c1.
Vec tourner(const Quat& q, const Vec& v)
{
    const Vec u = {q.x, q.y, q.z};
    const Vec c1 = vectoriel(u, v);
    const Vec c2 = vectoriel(u, c1);
    return {v.x + 2 * q.w * c1.x + 2 * c2.x,
            v.y + 2 * q.w * c1.y + 2 * c2.y,
            v.z + 2 * q.w * c1.z + 2 * c2.z};
}

struct Millimes
{
    long long x, y, z;
};

Millimes arrondir(const Vec& v)
{
    return {std::llround(v.x * 1000.0), std::llround(v.y * 1000.0), std::llround(v.z * 1000.0)};
}

bool egaux(const Millimes& a, const Millimes& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

void afficher(const Millimes& m)
{
    std::cout << ' ' << m.x << ' ' << m.y << ' ' << m.z;
}

int main()
{
    std::string ordre;
    int nombre = 0;
    if (!(std::cin >> ordre >> nombre))
        return 0;

    const Vec avantRepos = {0, 0, -1};
    const Vec hautRepos = {0, 1, 0};
    int erreurs = 0;

    for (int i = 1; i <= nombre; ++i)
    {
        long long lacet = 0, tangage = 0;
        std::cin >> lacet >> tangage;
        const double ha = lacet * PI / 180.0 / 2.0;
        const double hb = tangage * PI / 180.0 / 2.0;

        // le quaternion voyage en quatre nombres, dans l'ordre x y z w
        Quat envoye;
        envoye.x = std::cos(ha) * std::sin(hb);
        envoye.y = std::sin(ha) * std::cos(hb);
        envoye.z = -std::sin(ha) * std::sin(hb);
        envoye.w = std::cos(ha) * std::cos(hb);
        const double fil[4] = {envoye.x, envoye.y, envoye.z, envoye.w};

        Quat relu;
        if (ordre == "WXYZ")
            relu = {fil[1], fil[2], fil[3], fil[0]}; // le premier nombre est pris pour w
        else
            relu = {fil[0], fil[1], fil[2], fil[3]};

        const Millimes avantE = arrondir(tourner(envoye, avantRepos));
        const Millimes hautE = arrondir(tourner(envoye, hautRepos));
        const Millimes avantR = arrondir(tourner(relu, avantRepos));
        const Millimes hautR = arrondir(tourner(relu, hautRepos));

        // on compare l'avant ET le haut : une tete a l'envers garde son avant
        std::string verdict = "JUSTE";
        if (!egaux(avantE, avantR))
            verdict = "FAUX";
        else if (!egaux(hautE, hautR))
            verdict = "RENVERSE";
        if (verdict != "JUSTE")
            ++erreurs;

        std::cout << i << " ENVOYE";
        afficher(avantE);
        afficher(hautE);
        std::cout << '\n' << i << " RECU";
        afficher(avantR);
        afficher(hautR);
        std::cout << ' ' << verdict << '\n';
    }

    std::cout << "ERREURS " << erreurs << " SUR " << (nombre > 0 ? nombre : 0) << '\n';
    return 0;
}
