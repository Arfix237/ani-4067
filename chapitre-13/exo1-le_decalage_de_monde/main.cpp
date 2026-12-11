#include <cmath>
#include <cstdio>
#include <iostream>

int main()
{
    const double pi = 3.14159265358979323846;

    long long v = 0;
    long long dz = 0;
    long long n = 0;
    std::cin >> v >> dz >> n;

    if (n == 0)
    {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }

    // Le decalage reste en double : on n'arrondit qu'a l'affichage.
    double decX = 0.0;
    double decZ = 0.0;
    double distance = 0.0;

    for (long long i = 1; i <= n; ++i)
    {
        long long lacet = 0;
        long long tangage = 0;
        long long sx = 0;
        long long sy = 0;
        long long dt = 0;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const char* etat = "MARCHE";

        const long long carre = sx * sx + sy * sy;
        if (carre < dz * dz)
        {
            // Zone morte : on compare les carres, en entiers.
            etat = "ZONE_MORTE";
        }
        else
        {
            const double rl = static_cast<double>(lacet) * pi / 180.0;
            const double rt = static_cast<double>(tangage) * pi / 180.0;

            // Avant du regard, aplati : la composante verticale est ignoree.
            double fx = -std::sin(rl) * std::cos(rt);
            double fz = -std::cos(rl) * std::cos(rt);
            const double l = std::sqrt(fx * fx + fz * fz);

            if (l <= 0.0001)
            {
                // Garde-fou : regard vertical, on ne divise pas.
                etat = "VERTICAL";
            }
            else
            {
                fx /= l;
                fz /= l;
                const double rx = -fz;
                const double rz = fx;

                const double a = std::sqrt(static_cast<double>(carre)) / 1000.0;
                const double m = static_cast<double>(dz) / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double d = static_cast<double>(v) * u
                               * static_cast<double>(dt) / 1000.0;

                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);

                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;

                decX += px;
                decZ += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }

        std::printf("%lld %lld %lld %s\n", i, std::llround(decX),
                    std::llround(decZ), etat);
    }

    std::printf("DISTANCE %lld\n", std::llround(distance));
    return 0;
}
