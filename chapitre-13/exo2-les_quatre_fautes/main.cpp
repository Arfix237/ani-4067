#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

int main()
{
    const double pi = 3.14159265358979323846;

    long long v = 0;
    long long n = 0;
    std::cin >> v >> n;

    if (n == 0)
    {
        std::printf("AUCUNE POSE\n");
        return 0;
    }

    long long nPlonge = 0;
    long long nMonte = 0;
    long long nLent = 0;
    long long nRoule = 0;
    long long nGarde = 0;

    const double vd = static_cast<double>(v);

    for (long long i = 1; i <= n; ++i)
    {
        long long lacet = 0;
        long long tangage = 0;
        long long roulis = 0;
        std::cin >> lacet >> tangage >> roulis;

        const double rl = static_cast<double>(lacet) * pi / 180.0;
        const double rt = static_cast<double>(tangage) * pi / 180.0;
        const double rr = static_cast<double>(roulis) * pi / 180.0;

        const double fx = -std::cos(rt) * std::sin(rl);
        const double fy = std::sin(rt);
        const double fz = -std::cos(rt) * std::cos(rl);
        const double ry = std::sin(rr) * std::cos(rt);

        const double horizontal = std::sqrt(fx * fx + fz * fz);

        // On arrondit d'abord, puis on compare les valeurs arrondies.
        const long long vy = std::llround(vd * fy);
        const long long h = std::llround(vd * horizontal);
        const long long ly = std::llround(vd * ry);

        std::string symptomes;
        if (vy < 0)
        {
            symptomes += " PLONGE";
            ++nPlonge;
        }
        if (vy > 0)
        {
            symptomes += " MONTE";
            ++nMonte;
        }
        if (h < v)
        {
            symptomes += " LENT";
            ++nLent;
        }
        if (ly != 0)
        {
            symptomes += " ROULE";
            ++nRoule;
        }
        // Le garde-fou se teste avant tout arrondi.
        if (horizontal <= 0.0001)
        {
            symptomes += " GARDE";
            ++nGarde;
        }
        if (symptomes.empty())
        {
            symptomes = " AUCUNE";
        }

        std::printf("%lld %lld %lld %lld%s\n", i, vy, h, ly, symptomes.c_str());
    }

    std::printf("PLONGE %lld MONTE %lld LENT %lld ROULE %lld GARDE %lld\n",
                nPlonge, nMonte, nLent, nRoule, nGarde);
    return 0;
}
