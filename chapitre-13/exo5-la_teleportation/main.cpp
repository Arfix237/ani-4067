#include <cstdio>
#include <iostream>

int main()
{
    long long salle = 0;
    long long posX = 0;
    long long posZ = 0;
    long long n = 0;
    std::cin >> salle >> posX >> posZ >> n;

    bool tenue = false;     // la gachette etait tenue a l'image precedente
    bool valide = false;    // le point vise a la derniere image tenue
    long long viseX = 0;
    long long viseZ = 0;
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i)
    {
        long long g = 0;
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1)
        {
            tenue = true;
            valide = false;

            if (dy < 0)
            {
                // Division faite a la fin, tronquee vers zero.
                const long long x = ox + dx * oy / (-dy);
                const long long z = oz + dz * oy / (-dy);
                if (x >= -salle && x <= salle && z >= -salle && z <= salle)
                {
                    valide = true;
                    viseX = x;
                    viseZ = z;
                }
            }

            if (valide)
            {
                std::printf("%lld VISE %lld %lld\n", i, viseX, viseZ);
            }
            else
            {
                std::printf("%lld VISE HORS\n", i);
            }
        }
        else if (tenue)
        {
            // Relachement : on saute vers le dernier point vise, s'il est valide.
            if (valide)
            {
                posX = viseX;
                posZ = viseZ;
                ++sauts;
                std::printf("%lld SAUT %lld %lld\n", i, posX, posZ);
            }
            else
            {
                std::printf("%lld ANNULE\n", i);
            }
            tenue = false;
            valide = false;
        }
    }

    std::printf("POSITION %lld %lld\n", posX, posZ);
    std::printf("SAUTS %lld\n", sauts);
    return 0;
}
