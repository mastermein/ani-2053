#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Besoin {
    std::string nom;
    std::string moment;
};

int main() {
    std::vector<Besoin> besoins;
    std::vector<std::string> seance;
    std::set<std::string> dossier;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        std::string type;
        flux >> type;
        if (type == "BESOIN") {
            Besoin b;
            flux >> b.nom >> b.moment;
            besoins.push_back(b);
        } else if (type == "LIVRE") {
            std::string nom;
            flux >> nom;
            dossier.insert(nom);
        } else if (type == "SEANCE") {
            std::string action;
            while (flux >> action) {
                seance.push_back(action);
            }
        }
    }

    std::vector<std::string> moments{"LANCEMENT"};
    moments.insert(moments.end(), seance.begin(), seance.end());

    int essais = 0;
    int ajoutes = 0;
    bool reussi = false;
    while (!reussi) {
        ++essais;
        reussi = true;
        for (const std::string& moment : moments) {
            for (const Besoin& b : besoins) {
                if (b.moment == moment && dossier.count(b.nom) == 0) {
                    std::cout << "ESSAI " << essais << ' ' << moment
                              << " MANQUE " << b.nom << '\n';
                    dossier.insert(b.nom);
                    ++ajoutes;
                    reussi = false;
                    break;
                }
            }
            if (!reussi) {
                break;
            }
        }
    }
    std::cout << "ESSAI " << essais << " OK\n";
    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "AJOUTES " << ajoutes << '\n';

    std::set<std::string> jouees(moments.begin(), moments.end());
    std::set<std::string> cites;
    std::cout << "RISQUES";
    for (const Besoin& b : besoins) {
        if (jouees.count(b.moment) == 0 && dossier.count(b.nom) == 0
            && cites.insert(b.nom).second) {
            std::cout << ' ' << b.nom;
        }
    }
    if (cites.empty()) {
        std::cout << " AUCUN";
    }
    std::cout << '\n';
    return 0;
}
