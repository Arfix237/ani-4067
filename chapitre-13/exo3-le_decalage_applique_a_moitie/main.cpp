#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Objet
{
    std::string nom;
    char type;
    long long x;
    long long y;
    long long z;
};

int main()
{
    long long n = 0;
    std::cin >> n;

    // Le decalage est la somme des pas ; la hauteur n'en recoit jamais.
    long long ox = 0;
    long long oz = 0;
    for (long long i = 0; i < n; ++i)
    {
        long long dx = 0;
        long long dz = 0;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx = 0;
    long long ty = 0;
    long long tz = 0;
    std::cin >> tx >> ty >> tz;

    long long m = 0;
    std::cin >> m;

    std::vector<Objet> objets(static_cast<size_t>(m));
    for (long long i = 0; i < m; ++i)
    {
        std::string type;
        Objet& o = objets[static_cast<size_t>(i)];
        std::cin >> o.nom >> type >> o.x >> o.y >> o.z;
        o.type = type.empty() ? 'D' : type[0];
    }

    std::printf("DECALAGE %lld %lld\n", ox, oz);

    if (m == 0)
    {
        std::printf("AUCUN OBJET\n");
        return 0;
    }

    // La camera est decalee dans les deux versions.
    const long long cx = tx + ox;
    const long long cy = ty;
    const long long cz = tz + oz;

    std::string decroches;

    for (const Objet& o : objets)
    {
        long long jx = o.x;
        long long jy = o.y;
        long long jz = o.z;
        if (o.type == 'S')
        {
            // Version juste : ce qui est suivi suit le decalage.
            jx += ox;
            jz += oz;
        }
        // Version a moitie : l'objet reste ou il etait. Le decor ne bouge jamais.
        const long long mx = o.x;
        const long long my = o.y;
        const long long mz = o.z;

        const long long vjx = jx - cx;
        const long long vjy = jy - cy;
        const long long vjz = jz - cz;
        const long long vmx = mx - cx;
        const long long vmy = my - cy;
        const long long vmz = mz - cz;

        std::printf("%s JUSTE %lld %lld %lld MOITIE %lld %lld %lld\n",
                    o.nom.c_str(), vjx, vjy, vjz, vmx, vmy, vmz);

        if (vjx != vmx || vjy != vmy || vjz != vmz)
        {
            decroches += " " + o.nom;
        }
    }

    if (decroches.empty())
    {
        std::printf("DECROCHES AUCUN\n");
    }
    else
    {
        std::printf("DECROCHES%s\n", decroches.c_str());
    }
    return 0;
}
