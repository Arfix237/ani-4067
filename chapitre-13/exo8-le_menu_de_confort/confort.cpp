#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// Un entier ne s'ecrit qu'avec des chiffres. Renvoie faux sinon.
static bool LireEntier(const std::string& texte, long long& valeur)
{
    if (texte.empty() || texte.size() > 9)
    {
        return false;
    }
    long long r = 0;
    for (char c : texte)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
        r = r * 10 + (c - '0');
    }
    valeur = r;
    return true;
}

struct Reglage
{
    const char* cle;
    std::string valeur;
    bool choisi;
};

static bool Parmi(const std::string& v, const char* const* permises, int nb)
{
    for (int i = 0; i < nb; ++i)
    {
        if (v == permises[i])
        {
            return true;
        }
    }
    return false;
}

int main()
{
    // Les cinq reglages, dans l'ordre d'affichage, avec le defaut prudent.
    Reglage reglages[5] = {
        {"deplacement", "teleportation", false},
        {"rotation", "crans", false},
        {"angle", "30", false},
        {"vignettage", "modere", false},
        {"vitesse", "2500", false},
    };

    const char* const deplacements[] = {"teleportation", "continu"};
    const char* const rotations[] = {"crans", "continue"};
    const char* const vignettages[] = {"aucun", "leger", "modere", "fort"};

    int n = 0;
    std::cin >> n;

    std::string refuses;
    std::string inconnues;

    for (int i = 0; i < n; ++i)
    {
        std::string cle;
        std::string valeur;
        std::cin >> cle >> valeur;

        int index = -1;
        for (int j = 0; j < 5; ++j)
        {
            if (cle == reglages[j].cle)
            {
                index = j;
            }
        }

        if (index < 0)
        {
            inconnues += " " + cle;
            continue;
        }

        bool permise = false;
        std::string retenue = valeur;
        long long nombre = 0;

        switch (index)
        {
        case 0:
            permise = Parmi(valeur, deplacements, 2);
            break;
        case 1:
            permise = Parmi(valeur, rotations, 2);
            break;
        case 2:
            permise = LireEntier(valeur, nombre) && nombre >= 15 && nombre <= 90;
            break;
        case 3:
            permise = Parmi(valeur, vignettages, 4);
            break;
        default:
            permise = LireEntier(valeur, nombre) && nombre >= 1000
                   && nombre <= 3000;
            break;
        }

        if (permise)
        {
            if (index == 2 || index == 4)
            {
                retenue = std::to_string(nombre);
            }
            reglages[index].valeur = retenue;
            reglages[index].choisi = true;
        }
        else
        {
            // La valeur est refusee : la cle garde son defaut.
            refuses += " " + cle;
        }
    }

    for (int j = 0; j < 5; ++j)
    {
        std::printf("%s %s %s\n", reglages[j].cle, reglages[j].valeur.c_str(),
                    reglages[j].choisi ? "CHOISI" : "DEFAUT");
    }

    // Ces deux-la ne se choisissent pas.
    std::printf("acceleration aucune FIXE\n");
    std::printf("vertical jamais FIXE\n");

    if (refuses.empty())
    {
        std::printf("REFUSES AUCUN\n");
    }
    else
    {
        std::printf("REFUSES%s\n", refuses.c_str());
    }

    if (inconnues.empty())
    {
        std::printf("INCONNUES AUCUNE\n");
    }
    else
    {
        std::printf("INCONNUES%s\n", inconnues.c_str());
    }
    return 0;
}
