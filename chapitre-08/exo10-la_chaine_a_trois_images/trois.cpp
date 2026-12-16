#include <algorithm>
#include <iostream>

int main()
{
    int k = 0;
    std::cin >> k;

    for (int s = 0; s < k; ++s) {
        int n = 1;
        int l = 0;
        int t = 0;
        std::cin >> n >> l >> t;

        std::cout << "CIBLES " << n << " " << l;
        int conflits = 0;
        for (int u = 1; u <= t; ++u) {
            int image = (u - 1) % n;
            std::cout << " " << image;

            // Conflit : l'image a ete soumise par une des L trames d'avant.
            bool conflit = false;
            for (int w = std::max(1, u - l); w <= u - 1; ++w) {
                if ((w - 1) % n == image) {
                    conflit = true;
                }
            }
            if (conflit) {
                ++conflits;
            }
        }
        std::cout << "\n";
        std::cout << "CONFLITS " << n << " " << l << " " << conflits << "\n";
    }
    return 0;
}
