#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Config {
    std::string modele;
    double mn;
    double mx;
    double c;
};

static double gain(const Config& cfg, double d)
{
    double g = 1.0;
    if (cfg.modele == "INVERSE") {
        if (d < cfg.mn) {
            g = 1.0;
        } else if (d > cfg.mx) {
            g = 0.0;
        } else {
            g = cfg.mn / (cfg.mn + cfg.c * (d - cfg.mn));
        }
    } else if (cfg.modele == "LINEAIRE") {
        g = 1.0 - cfg.c * (d - cfg.mn) / (cfg.mx - cfg.mn);
    } else if (cfg.modele == "EXPONENTIEL") {
        if (d < cfg.mn) {
            g = 1.0;
        } else {
            g = std::pow(d / cfg.mn, -cfg.c);
        }
    } else {
        g = 1.0;
    }
    return std::min(1.0, std::max(0.0, g));
}

static long long arrondi(double g)
{
    return static_cast<long long>(std::floor(g * 1000.0 + 0.5));
}

int main()
{
    int k = 0;
    std::cin >> k;
    std::vector<Config> configs;
    for (int i = 0; i < k; ++i) {
        Config cfg;
        double r = 0.0;
        std::cin >> cfg.modele >> cfg.mn >> cfg.mx >> r;
        cfg.c = r / 100.0;
        configs.push_back(cfg);
    }

    int n = 0;
    std::cin >> n;
    std::vector<double> distances;
    for (int i = 0; i < n; ++i) {
        double d = 0.0;
        std::cin >> d;
        distances.push_back(d);
    }

    for (int i = 0; i < k; ++i) {
        long long plusPetit = 0;
        long long plusGrand = 0;
        bool premier = true;
        for (double d : distances) {
            long long v = arrondi(gain(configs[i], d));
            if (premier) {
                plusPetit = v;
                plusGrand = v;
                premier = false;
            } else {
                plusPetit = std::min(plusPetit, v);
                plusGrand = std::max(plusGrand, v);
            }
            std::printf("%d %lld %lld.%03lld\n", i + 1, static_cast<long long>(d), v / 1000, v % 1000);
        }
        long long e = plusGrand - plusPetit;
        std::printf("%d ECART %lld.%03lld\n", i + 1, e / 1000, e % 1000);
    }
    return 0;
}
