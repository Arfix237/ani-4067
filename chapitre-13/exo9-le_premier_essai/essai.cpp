#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Evenement
{
    long long t;
    std::string type;
    std::string genre;
};

static const char* Risque(const std::string& genre)
{
    if (genre == "TETE" || genre == "MARCHE")
    {
        return "NUL";
    }
    if (genre == "CONSTANTE")
    {
        return "FAIBLE";
    }
    if (genre == "ACCELERE" || genre == "VERTICAL")
    {
        return "FORT";
    }
    return "TRES_FORT"; // ROTATION et SUBI
}

static bool EstFort(const char* risque)
{
    return std::string(risque) == "FORT" || std::string(risque) == "TRES_FORT";
}

int main()
{
    long long duree = 0;
    int n = 0;
    std::cin >> duree >> n;

    std::vector<Evenement> evenements(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i)
    {
        std::cin >> evenements[static_cast<size_t>(i)].t
                 >> evenements[static_cast<size_t>(i)].type
                 >> evenements[static_cast<size_t>(i)].genre;
    }

    // Le premier signe fixe l'instant d'arret (sinon, la fin de l'essai).
    bool aSigne = false;
    long long instantSigne = 0;
    std::string genreSigne;
    for (const Evenement& e : evenements)
    {
        if (e.type == "SIGNE")
        {
            aSigne = true;
            instantSigne = e.t;
            genreSigne = e.genre;
            break;
        }
    }
    const long long arret = aSigne ? instantSigne : duree;

    // Un MOUVEMENT commence un segment, jusqu'au mouvement suivant ou T.
    std::vector<size_t> mouvements;
    for (size_t i = 0; i < evenements.size(); ++i)
    {
        if (evenements[i].type == "MOUVEMENT")
        {
            mouvements.push_back(i);
        }
    }

    long long conflit = 0;

    if (mouvements.empty())
    {
        std::printf("SEGMENT AUCUN\n");
    }

    for (size_t k = 0; k < mouvements.size(); ++k)
    {
        const Evenement& e = evenements[mouvements[k]];
        const long long debut = e.t;
        const long long fin = (k + 1 < mouvements.size())
                                ? evenements[mouvements[k + 1]].t
                                : duree;
        const char* risque = Risque(e.genre);

        std::printf("SEGMENT %lld %lld %s %s\n", debut, fin, e.genre.c_str(),
                    risque);

        // Les secondes de risque fort ou tres fort avant l'arret
        if (EstFort(risque))
        {
            const long long bout = (fin < arret) ? fin : arret;
            if (bout > debut)
            {
                conflit += bout - debut;
            }
        }
    }

    if (aSigne)
    {
        std::printf("PREMIER_SIGNE %lld %s\n", instantSigne, genreSigne.c_str());
    }
    else
    {
        std::printf("PREMIER_SIGNE AUCUN\n");
    }
    std::printf("ARRET %lld\n", arret);
    std::printf("CONFLIT %lld\n", conflit);
    std::printf("DE_TROP %lld\n", duree - arret);
    return 0;
}
