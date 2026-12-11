#include <cstdio>
#include <iostream>

static long long Abs(long long a)
{
    return a < 0 ? -a : a;
}

int main()
{
    long long seuil = 0;
    long long cran = 0;
    long long n = 0;
    std::cin >> seuil >> cran >> n;

    if (n == 0)
    {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    long long crans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= n; ++i)
    {
        long long a = 0;
        std::cin >> a;

        if (Abs(a) > seuil)
        {
            ++sansArmement;
        }

        long long pivot = 0;
        if (!arme && Abs(a) > seuil)
        {
            // Franchissement du seuil : un cran, puis le manche est arme.
            pivot = (a > 0) ? cran : -cran;
            arme = true;
            ++crans;
        }
        else if (arme && 2 * Abs(a) < seuil)
        {
            // Il faut relacher sous la moitie du seuil pour recommencer.
            arme = false;
        }

        cumul += pivot;
        const long long lacet = ((cumul % 360) + 360) % 360;
        std::printf("%lld %lld %lld\n", i, pivot, lacet);
    }

    std::printf("CRANS %lld SANS_ARMEMENT %lld\n", crans, sansArmement);
    return 0;
}
