#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
 
struct Correction {
    std::string nom;
    int valeur;
    long long cout;
};
 
static void afficherListe(const std::string& titre, const std::vector<std::string>& noms) {
    std::cout << titre;
    if (noms.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& n : noms) {
        std::cout << ' ' << n;
    }
    std::cout << '\n';
}
 
int main() {
    int notes = 0, hesitations = 0, questions = 0, contournements = 0;
    int nonEssayes = 0, abandons = 0, annulations = 0;
    std::string premiere = "AUCUNE";
    std::vector<std::string> graves;
    std::vector<Correction> corrections;  // ordre de la premiere note gardee
 
    std::string heure, genre, nom;
    long long secondes, cout;
    int valeur;
    while (std::cin >> heure >> genre >> secondes >> valeur >> cout >> nom) {
        if (genre == "HESITATION" && secondes < 3) {
            continue;
        }
        ++notes;
        if (genre == "HESITATION") {
            ++hesitations;
        } else if (genre == "QUESTION") {
            ++questions;
        } else if (genre == "CONTOURNEMENT") {
            ++contournements;
        } else if (genre == "NON_ESSAYE") {
            ++nonEssayes;
        } else if (genre == "ABANDON") {
            ++abandons;
            graves.push_back(nom);
        } else if (genre == "ANNULATION") {
            if (annulations == 0) {
                premiere = heure;
            }
            ++annulations;
        }
 
        auto it = std::find_if(corrections.begin(), corrections.end(),
                               [&](const Correction& c) { return c.nom == nom; });
        if (it == corrections.end()) {
            corrections.push_back({nom, valeur, cout});
        } else {
            it->valeur = std::max(it->valeur, valeur);
        }
    }
 
    std::vector<std::string> jourMeme;
    std::vector<Correction> reste;
    for (const Correction& c : corrections) {
        if (c.cout <= 5) {
            jourMeme.push_back(c.nom);
        } else {
            reste.push_back(c);
        }
    }
    // stable_sort garde l'ordre des places en cas d'egalite
    std::stable_sort(reste.begin(), reste.end(), [](const Correction& a, const Correction& b) {
        if (a.valeur != b.valeur) {
            return a.valeur > b.valeur;
        }
        return a.cout < b.cout;
    });
    std::vector<std::string> ensuite;
    for (const Correction& c : reste) {
        ensuite.push_back(c.nom);
    }
 
    std::cout << "NOTES " << notes << '\n'
              << "HESITATIONS " << hesitations << '\n'
              << "QUESTIONS " << questions << '\n'
              << "CONTOURNEMENTS " << contournements << '\n'
              << "NON_ESSAYES " << nonEssayes << '\n'
              << "ABANDONS " << abandons << '\n'
              << "ANNULATIONS " << annulations << '\n'
              << "PREMIERE_ANNULATION " << premiere << '\n';
    afficherListe("LE_PLUS_GRAVE", graves);
    afficherListe("JOUR_MEME", jourMeme);
    afficherListe("ENSUITE", ensuite);
    return 0;
}
 
