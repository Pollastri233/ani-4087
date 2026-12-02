#include <iostream>
#include <string>
#include <vector>

int main()
{
    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    long long mono = 0;
    long long stereo = 0;
    std::vector<std::string> doublent;

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long cout_us = 0;
        std::string p;
        if (!(std::cin >> nom >> cout_us >> p)) {
            break;
        }
        mono += cout_us;
        if (p == "V") {
            stereo += 2 * cout_us;
            doublent.push_back(nom);
        } else {
            stereo += cout_us;
        }
    }

    const long long naif = 2 * mono;
    const long long economie = naif - stereo;

    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        std::cout << "RAPPORT " << (stereo * 100 / mono) << "\n";
    }
    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << economie << "\n";

    if (doublent.empty()) {
        std::cout << "DOUBLENT AUCUN\n";
    } else {
        std::cout << "DOUBLENT";
        for (std::vector<std::string>::size_type i = 0; i < doublent.size(); ++i) {
            std::cout << " " << doublent[i];
        }
        std::cout << "\n";
    }
    return 0;
}