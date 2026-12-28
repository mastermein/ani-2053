#include <iostream>
#include <set>
#include <string>
#include <vector>

static bool estLettreOuChiffre(unsigned long c) {
    if (c < 128) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    }
    // Lettres accentuees francaises (sans les signes de multiplication et division)
    if (c >= 0xC0 && c <= 0xFF) {
        return c != 0xD7 && c != 0xF7;
    }
    return c == 0x152 || c == 0x153 || c == 0x178;
}

static std::vector<std::string> decouper(const std::string& ligne) {
    std::vector<std::string> mots;
    std::string mot;
    std::size_t i = 0;
    while (i < ligne.size()) {
        unsigned char tete = static_cast<unsigned char>(ligne[i]);
        std::size_t taille = 1;
        unsigned long code = tete;
        if ((tete & 0xE0) == 0xC0) {
            taille = 2;
            code = tete & 0x1F;
        } else if ((tete & 0xF0) == 0xE0) {
            taille = 3;
            code = tete & 0x0F;
        } else if ((tete & 0xF8) == 0xF0) {
            taille = 4;
            code = tete & 0x07;
        }
        for (std::size_t k = 1; k < taille && i + k < ligne.size(); ++k) {
            code = (code << 6) | (static_cast<unsigned char>(ligne[i + k]) & 0x3F);
        }

        if (estLettreOuChiffre(code)) {
            if (code >= 'A' && code <= 'Z') {
                mot += static_cast<char>(code - 'A' + 'a');
            } else {
                mot += ligne.substr(i, taille);
            }
        } else if (!mot.empty()) {
            mots.push_back(mot);
            mot.clear();
        }
        i += taille;
    }
    if (!mot.empty()) {
        mots.push_back(mot);
    }
    return mots;
}

static bool estAnnee(const std::string& m) {
    return m.size() == 4 && m.compare(0, 2, "20") == 0
        && m.find_first_not_of("0123456789") == std::string::npos;
}

int main() {
    const std::set<std::string> excuses{
        "désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"};
    const std::set<std::string> promesses{
        "bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"};
    const std::set<std::string> jargons{
        "texture", "sérialiser", "sérialisation", "importer", "instance",
        "compiler", "pointeur", "mémoire", "bibliothèque", "shader"};

    int lignes = 0, nbExcuses = 0, nbPromesses = 0, nbJargons = 0;
    bool faute = false;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (ligne.find_first_not_of(" \t\r") == std::string::npos) {
            continue;
        }
        ++lignes;
        bool excuse = false, promesse = false, jargon = false;
        for (const std::string& m : decouper(ligne)) {
            if (excuses.count(m) > 0) {
                excuse = true;
            }
            if (promesses.count(m) > 0 || estAnnee(m)) {
                promesse = true;
            }
            if (jargons.count(m) > 0) {
                jargon = true;
            }
        }

        std::cout << lignes;
        if (excuse) {
            std::cout << " EXCUSE";
            ++nbExcuses;
        }
        if (promesse) {
            std::cout << " PROMESSE";
            ++nbPromesses;
        }
        if (jargon) {
            std::cout << " JARGON";
            ++nbJargons;
        }
        if (!excuse && !promesse && !jargon) {
            std::cout << " OK";
        } else {
            faute = true;
        }
        std::cout << '\n';
    }

    bool tropLong = lignes > 20;
    std::cout << "LIGNES " << lignes << '\n'
              << "EXCUSES " << nbExcuses << '\n'
              << "PROMESSES " << nbPromesses << '\n'
              << "JARGONS " << nbJargons << '\n'
              << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << '\n'
              << "VERDICT "
              << (lignes == 0 ? "VIDE" : (faute || tropLong ? "A_RECRIRE" : "HONNETE"))
              << '\n';
    return 0;
}
