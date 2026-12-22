#include <algorithm>
#include <cstdint>
#include <iostream>
#include <set>

int main()
{
    std::int64_t intervalle = 0;
    std::int64_t borne = 0;
    std::int64_t n = 0;
    std::cin >> intervalle >> borne >> n;

    // Le set elimine les doublons et trie les numeros
    std::set<std::int64_t> numeros;
    for (std::int64_t i = 0; i < n; ++i)
    {
        std::int64_t numero = 0;
        std::cin >> numero;
        numeros.insert(numero);
    }

    const std::int64_t recus = static_cast<std::int64_t>(numeros.size());
    const std::int64_t doublons = n - recus;

    std::int64_t attendus = 0;
    std::int64_t perdus = 0;
    std::int64_t centiemes = 0;
    std::int64_t rafale = 0;
    std::int64_t silence = 0;

    if (!numeros.empty())
    {
        attendus = *numeros.rbegin() - *numeros.begin() + 1;
        perdus = attendus - recus;

        // Taux en centiemes de pour cent, la moitie arrondie vers le haut
        centiemes = (2 * perdus * 10000 + attendus) / (2 * attendus);

        std::int64_t precedent = *numeros.begin();
        for (const std::int64_t numero : numeros)
        {
            rafale = std::max(rafale, numero - precedent - 1);
            precedent = numero;
        }
        silence = (rafale + 1) * intervalle;
    }

    std::cout << "RECUS " << recus << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';
    std::cout << "ATTENDUS " << attendus << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    std::cout << "TAUX " << centiemes / 100 << '.' << (centiemes % 100) / 10 << centiemes % 10 << '\n';
    std::cout << "RAFALE " << rafale << '\n';
    std::cout << "SILENCE " << silence << '\n';
    std::cout << "VERDICT " << (silence > borne ? "FIGE" : "FLUIDE") << '\n';
    return 0;
}
