#include <cstdint>
#include <iostream>

int main()
{
    int nb = 0;
    std::cin >> nb;

    int refusees = 0;
    int fauxSigne = 0;
    int fauxNonSigne = 0;

    for (int i = 0; i < nb; ++i) {
        long long n = 0;
        long long r = 0;
        std::cin >> n >> r;

        if (n == 0 || n > 4) {
            std::cout << n << " " << r << " REFUSEE\n";
            ++refusees;
            continue;
        }

        long long prochaine = r % n;
        long long juste = (prochaine + n - 1) % n;

        int p = static_cast<int>(prochaine);
        int ni = static_cast<int>(n);
        int signe = (p - 1) % ni;

        std::uint32_t pu = static_cast<std::uint32_t>(prochaine);
        std::uint32_t nu = static_cast<std::uint32_t>(n);
        std::uint32_t nonsigne = (pu - 1u) % nu;

        if (static_cast<long long>(signe) != juste) {
            ++fauxSigne;
        }
        if (static_cast<long long>(nonsigne) != juste) {
            ++fauxNonSigne;
        }

        std::cout << n << " " << r << " " << prochaine << " " << juste << " "
                  << signe << " " << nonsigne << "\n";
    }

    std::cout << "REFUSEES " << refusees << "\n";
    std::cout << "FAUX SIGNE " << fauxSigne << "\n";
    std::cout << "FAUX NON SIGNE " << fauxNonSigne << "\n";
    return 0;
}
