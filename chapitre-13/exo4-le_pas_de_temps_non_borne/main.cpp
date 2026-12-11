#include <cstdio>
#include <iostream>

// Valeur absolue sur 64 bits.
static long long Abs(long long a)
{
    return a < 0 ? -a : a;
}

int main()
{
    long long v = 0;
    long long borne = 0;
    long long remplace = 0;
    std::cin >> v >> borne >> remplace;

    long long t0 = 0;
    long long n = 0;
    std::cin >> t0 >> n;

    if (n == 0)
    {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }

    long long precedent = t0;

    long long distSans = 0;
    long long sautSans = 0;
    long long imageSans = 0;

    long long distAvec = 0;
    long long sautAvec = 0;
    long long imageAvec = 0;

    long long remplaces = 0;

    for (long long i = 1; i <= n; ++i)
    {
        long long t = 0;
        long long p = 0;
        std::cin >> t >> p;

        // Le pas se calcule depuis l'instant precedent (t0 pour la premiere).
        const long long pas = t - precedent;
        precedent = t;

        // Sans borne
        const long long depSans = v * pas * p;
        distSans += depSans;
        if (Abs(depSans) > sautSans)
        {
            sautSans = Abs(depSans);
            imageSans = i;
        }

        // Avec borne : un pas negatif ou trop grand est remplace.
        long long pasBorne = pas;
        if (pas < 0 || pas > borne)
        {
            pasBorne = remplace;
            ++remplaces;
        }
        const long long depAvec = v * pasBorne * p;
        distAvec += depAvec;
        if (Abs(depAvec) > sautAvec)
        {
            sautAvec = Abs(depAvec);
            imageAvec = i;
        }
    }

    std::printf("SANS_BORNE DISTANCE %lld SAUT %lld IMAGE ", distSans, sautSans);
    if (sautSans == 0)
    {
        std::printf("AUCUNE\n");
    }
    else
    {
        std::printf("%lld\n", imageSans);
    }

    std::printf("AVEC_BORNE DISTANCE %lld SAUT %lld IMAGE ", distAvec, sautAvec);
    if (sautAvec == 0)
    {
        std::printf("AUCUNE\n");
    }
    else
    {
        std::printf("%lld\n", imageAvec);
    }

    std::printf("REMPLACES %lld\n", remplaces);
    return 0;
}
