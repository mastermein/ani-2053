#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() 
{
    unsigned long long binaires = 0, textes = 0, sommets = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne)) 
    {
        // enlever un eventuel retour chariot (fichier venu de Windows)
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();

        std::istringstream flux(ligne);
        std::string mot;
        if (!(flux >> mot)) continue;  // ligne vide : on l'ignore

        if (mot == "FICHIER") 
        {
            std::string nom;
            unsigned long long taille = 0, n = 0;
            flux >> nom >> taille >> n;

            if (taille >= 84 && taille == 84 + 50 * n) 
            {
                std::cout << nom << " BINAIRE " << n << " TRIANGLES "
                          << 3 * n << " SOMMETS\n";
                binaires++;
                sommets += 3 * n;
            } 
            else 
            {
                std::cout << nom << " TEXTE\n";
                textes++;
            }
        } 
        else if (mot == "EXPORT") 
        {
            std::string nom;
            unsigned long long t = 0;
            flux >> nom >> t;
            std::cout << nom << " TAILLE " << 84 + 50 * t << "\n";
        } 
        else if (mot == "SOURCE") 
        {
            std::vector<std::string> gardees, perdues;
            std::string p;
            while (flux >> p) 
            {
                if (p == "POSITION" || p == "NORMALE") gardees.push_back(p);
                else perdues.push_back(p);
            }

            std::cout << "GARDE";
            if (gardees.empty()) std::cout << " AUCUNE";
            for (const std::string& g : gardees) std::cout << " " << g;
            std::cout << "\n";

            std::cout << "PERDU";
            if (perdues.empty()) std::cout << " AUCUNE";
            for (const std::string& x : perdues) std::cout << " " << x;
            std::cout << "\n";
        }
    }

    std::cout << "BINAIRES " << binaires << "\n";
    std::cout << "TEXTES " << textes << "\n";
    std::cout << "SOMMETS " << sommets << "\n";

    return 0;
}
