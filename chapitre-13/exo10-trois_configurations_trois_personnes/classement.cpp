#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    int p = 0;
    int c = 0;
    std::cin >> p >> c;

    if (p == 0)
    {
        std::printf("AUCUNE PERSONNE\n");
        return 0;
    }

    std::vector<std::string> configs(static_cast<size_t>(c));
    for (int j = 0; j < c; ++j)
    {
        std::cin >> configs[static_cast<size_t>(j)];
    }

    std::vector<std::string> noms(static_cast<size_t>(p));
    // note[i][j] : la note de la personne i a la configuration j (ordre des noms)
    std::vector<std::vector<long long> > note(
        static_cast<size_t>(p), std::vector<long long>(static_cast<size_t>(c), 0));
    // essai[i][k] : la note donnee au k-ieme essai de la personne i
    std::vector<std::vector<long long> > essai(
        static_cast<size_t>(p), std::vector<long long>(static_cast<size_t>(c), 0));

    for (int i = 0; i < p; ++i)
    {
        std::cin >> noms[static_cast<size_t>(i)];
        for (int k = 0; k < c; ++k)
        {
            std::string nom;
            long long valeur = 0;
            std::cin >> nom >> valeur;
            essai[static_cast<size_t>(i)][static_cast<size_t>(k)] = valeur;
            for (int j = 0; j < c; ++j)
            {
                if (configs[static_cast<size_t>(j)] == nom)
                {
                    note[static_cast<size_t>(i)][static_cast<size_t>(j)] = valeur;
                }
            }
        }
    }

    // Classement de chaque personne : meilleure note d'abord, a note egale
    // l'ordre de la ligne des noms (tri stable).
    std::vector<std::vector<int> > classement(static_cast<size_t>(p));
    for (int i = 0; i < p; ++i)
    {
        std::vector<int>& r = classement[static_cast<size_t>(i)];
        for (int j = 0; j < c; ++j)
        {
            r.push_back(j);
        }
        const std::vector<long long>& ni = note[static_cast<size_t>(i)];
        std::stable_sort(r.begin(), r.end(), [&ni](int a, int b) {
            return ni[static_cast<size_t>(a)] > ni[static_cast<size_t>(b)];
        });

        std::printf("%s", noms[static_cast<size_t>(i)].c_str());
        for (int j : r)
        {
            std::printf(" %s", configs[static_cast<size_t>(j)].c_str());
        }
        std::printf("\n");
    }

    bool identiques = true;
    for (int i = 1; i < p; ++i)
    {
        if (classement[static_cast<size_t>(i)] != classement[0])
        {
            identiques = false;
        }
    }
    std::printf("IDENTIQUES %s\n", identiques ? "OUI" : "NON");

    // Moyenne par configuration, en dixiemes, tronquee.
    for (int j = 0; j < c; ++j)
    {
        long long somme = 0;
        for (int i = 0; i < p; ++i)
        {
            somme += note[static_cast<size_t>(i)][static_cast<size_t>(j)];
        }
        std::printf("MOYENNE %s %lld\n", configs[static_cast<size_t>(j)].c_str(),
                    somme * 10 / p);
    }

    // Moyenne par rang de passage.
    for (int k = 0; k < c; ++k)
    {
        long long somme = 0;
        for (int i = 0; i < p; ++i)
        {
            somme += essai[static_cast<size_t>(i)][static_cast<size_t>(k)];
        }
        std::printf("PASSAGE %d %lld\n", k + 1, somme * 10 / p);
    }

    // Une configuration premiere (puis seconde) chez tout le monde ?
    for (int rang = 0; rang < 2; ++rang)
    {
        int trouve = -1;
        if (rang < c)
        {
            for (int j = 0; j < c && trouve < 0; ++j)
            {
                bool partout = true;
                for (int i = 0; i < p; ++i)
                {
                    if (classement[static_cast<size_t>(i)][static_cast<size_t>(rang)]
                        != j)
                    {
                        partout = false;
                    }
                }
                if (partout)
                {
                    trouve = j;
                }
            }
        }
        std::printf("%s %s\n", rang == 0 ? "PREMIER_PARTOUT" : "SECOND_PARTOUT",
                    trouve >= 0 ? configs[static_cast<size_t>(trouve)].c_str()
                                : "AUCUNE");
    }
    return 0;
}
