#include <iostream>
#include <sstream>
#include <string>

std::string lireLigne()
{
    std::string ligne;
    std::getline(std::cin, ligne);
    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();
    return ligne;
}

// Lit un nombre a partir de pos : espaces, signe facultatif, chiffres.
// Renvoie false s'il n'y a aucun chiffre. pos avance apres le nombre.
bool lireNombre(const std::string& texte, std::size_t& pos, long long& nombre)
{
    while (pos < texte.size() && texte[pos] == ' ')
        ++pos;

    bool negatif = false;
    if (pos < texte.size() && (texte[pos] == '+' || texte[pos] == '-'))
    {
        negatif = (texte[pos] == '-');
        ++pos;
    }

    bool chiffre = false;
    nombre = 0;
    while (pos < texte.size() && texte[pos] >= '0' && texte[pos] <= '9')
    {
        nombre = nombre * 10 + (texte[pos] - '0');
        chiffre = true;
        ++pos;
    }
    if (negatif)
        nombre = -nombre;
    return chiffre;
}

std::string interrupteur(const std::string& valeur)
{
    if (valeur[0] == '0' || valeur == "false")
        return "NON";
    return "OUI";
}

int main()
{
    // les reglages poses par le code
    std::istringstream premiere(lireLigne());
    std::string backend, demi, profondeur, liste;
    long long hz = 0, latence = 0;
    premiere >> backend >> hz >> demi >> profondeur >> liste >> latence;

    std::string loader = lireLigne();

    std::istringstream troisieme(lireLigne());
    std::string pose;
    long long valeursPose[5] = {0, 0, 0, 0, 0};
    troisieme >> pose;
    if (pose == "FIXE")
        for (long long& v : valeursPose)
            troisieme >> v;

    const std::string ligneM = lireLigne();
    const int nombre = ligneM.empty() ? 0 : std::stoi(ligneM);

    int appliquees = 0;
    int ignorees = 0;

    for (int i = 0; i < nombre; ++i)
    {
        const std::string ligne = lireLigne();
        const std::size_t egal = ligne.find('=');
        const std::string nom = ligne.substr(0, egal);
        const std::string valeur = (egal == std::string::npos) ? "" : ligne.substr(egal + 1);

        bool appliquee = false;

        if (valeur.empty())
        {
            appliquee = false; // le champ garde la valeur du code
        }
        else if (nom == "NK_XR_BACKEND")
        {
            if (valeur == "openxr")
            {
                backend = "OPENXR";
                appliquee = true;
            }
        }
        else if (nom == "NK_XR_HZ" || nom == "NK_XR_SIM_LATENCY_MS")
        {
            std::size_t pos = 0;
            long long n = 0;
            lireNombre(valeur, pos, n); // sans chiffre, n vaut 0
            if (nom == "NK_XR_HZ")
                hz = n;
            else
                latence = n;
            appliquee = true;
        }
        else if (nom == "NK_XR_HALF_RATE")
        {
            demi = interrupteur(valeur);
            appliquee = true;
        }
        else if (nom == "NK_XR_DEPTH_LAYER")
        {
            profondeur = interrupteur(valeur);
            appliquee = true;
        }
        else if (nom == "NK_XR_LIST_EXT")
        {
            liste = interrupteur(valeur);
            appliquee = true;
        }
        else if (nom == "NK_XR_OPENXR_LOADER")
        {
            loader = valeur;
            appliquee = true;
        }
        else if (nom == "NK_XR_SIM_POSE")
        {
            long long lus[5] = {0, 0, 0, 0, 0};
            int compte = 0;
            std::size_t pos = 0;
            while (compte < 5)
            {
                long long n = 0;
                if (!lireNombre(valeur, pos, n))
                    break;
                lus[compte] = n;
                ++compte;
                while (pos < valeur.size() && (valeur[pos] == ',' || valeur[pos] == ' '))
                    ++pos;
            }
            if (compte == 5)
            {
                pose = "FIXE";
                for (int k = 0; k < 5; ++k)
                    valeursPose[k] = lus[k];
                appliquee = true;
            }
        }
        // tout autre nom est ignore

        if (appliquee)
            ++appliquees;
        else
            ++ignorees;
    }

    std::cout << "BACKEND " << backend << '\n';
    std::cout << "HZ " << hz << '\n';
    std::cout << "DEMI " << demi << '\n';
    std::cout << "PROFONDEUR " << profondeur << '\n';
    std::cout << "LISTE " << liste << '\n';
    std::cout << "LOADER " << loader << '\n';
    std::cout << "LATENCE " << latence << '\n';
    if (pose == "FIXE")
    {
        std::cout << "POSE FIXE";
        for (long long v : valeursPose)
            std::cout << ' ' << v;
        std::cout << '\n';
    }
    else
    {
        std::cout << "POSE LIBRE\n";
    }
    std::cout << "APPLIQUEES " << appliquees << '\n';
    std::cout << "IGNOREES " << ignorees << '\n';
    return 0;
}
