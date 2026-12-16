#include <iostream>
#include <string>

struct Vecteur
{
    long long x = 0, y = 0, z = 0;
};

long long scalaire(const Vecteur& a, const Vecteur& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produit vectoriel f x u, dans cet ordre : il donne la droite.
Vecteur vectoriel(const Vecteur& f, const Vecteur& u)
{
    Vecteur r;
    r.x = f.y * u.z - f.z * u.y;
    r.y = f.z * u.x - f.x * u.z;
    r.z = f.x * u.y - f.y * u.x;
    return r;
}

bool estNul(const Vecteur& v)
{
    return v.x == 0 && v.y == 0 && v.z == 0;
}

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        nombre = 0;

    int incomplets = 0;
    for (int i = 1; i <= nombre; ++i)
    {
        Vecteur f, u, s;
        std::cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z;

        const Vecteur r = vectoriel(f, u);

        std::string cote;
        if (estNul(r))
        {
            cote = "SANS_DROITE"; // on teste la droite nulle avant tout
        }
        else
        {
            const long long valeur = scalaire(s, r);
            cote = valeur > 0 ? "DROITE" : (valeur < 0 ? "GAUCHE" : "MILIEU");
        }

        std::string haut;
        if (estNul(u))
        {
            haut = "INCONNU";
        }
        else
        {
            const long long valeur = scalaire(s, u);
            haut = valeur > 0 ? "DESSUS" : (valeur < 0 ? "DESSOUS" : "NIVEAU");
        }

        const long long valeurAvant = scalaire(s, f);
        const std::string avant =
            valeurAvant > 0 ? "DEVANT" : (valeurAvant < 0 ? "DERRIERE" : "TRAVERS");

        if (estNul(r) || estNul(u)) // compte une seule fois
            ++incomplets;

        std::cout << i << ' ' << cote << ' ' << haut << ' ' << avant << '\n';
    }

    std::cout << "INCOMPLETS " << incomplets << " SUR " << (nombre > 0 ? nombre : 0) << '\n';
    return 0;
}
