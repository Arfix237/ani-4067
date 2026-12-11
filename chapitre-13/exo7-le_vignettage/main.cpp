#include <cstdio>
#include <iostream>

// Division entiere arrondie a l'entier superieur (valeurs positives).
static long long PlafondDiv(long long a, long long b)
{
    return (a + b - 1) / b;
}

int main()
{
    long long vmax = 0;
    long long f = 0;
    long long pf = 0;
    long long po = 0;
    long long hz = 0;
    long long n = 0;
    std::cin >> vmax >> f >> pf >> po >> hz >> n;

    long long c = 0;
    long long maximum = 0;
    long long assombries = 0;

    for (long long i = 1; i <= n; ++i)
    {
        long long vitesse = 0;
        std::cin >> vitesse;

        // Une vitesse plus grande que vmax compte comme vmax.
        if (vitesse > vmax)
        {
            vitesse = vmax;
        }
        const long long cible = f * vitesse / vmax;

        // La fermeture ne saute jamais d'un coup a la cible.
        if (cible > c)
        {
            c += pf;
            if (c > cible)
            {
                c = cible;
            }
        }
        else if (cible < c)
        {
            c -= po;
            if (c < cible)
            {
                c = cible;
            }
        }

        if (c > maximum)
        {
            maximum = c;
        }
        if (c > 0)
        {
            ++assombries;
        }

        std::printf("%lld %lld %lld\n", i, cible, c);
    }

    const long long imagesF = PlafondDiv(f, pf);
    const long long imagesO = PlafondDiv(f, po);

    std::printf("FERMETURE %lld IMAGES %lld MS\n", imagesF, imagesF * 1000 / hz);
    std::printf("OUVERTURE %lld IMAGES %lld MS\n", imagesO, imagesO * 1000 / hz);
    std::printf("MAX %lld IMAGES_ASSOMBRIES %lld\n", maximum, assombries);
    return 0;
}
