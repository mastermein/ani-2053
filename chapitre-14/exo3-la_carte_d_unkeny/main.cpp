#include <iostream>
#include <map>
#include <string>

int main() 
{
    std::map<std::string, int> comptes_dossiers;
    int racine = 0;
    int total_fichiers = 0;

    std::string chemin;
    while (std::cin >> chemin) 
    {
        total_fichiers++;

        size_t pos = chemin.find('/');
        if (pos == std::string::npos) 
        {
            // Pas de '/' : fichier à la racine
            racine++;
        } 
        else 
        {
            // Tout avant le premier '/' est le dossier de premier niveau
            std::string dossier = chemin.substr(0, pos);
            comptes_dossiers[dossier]++;
        }
    }

    // Tri automatique par ordre ASCII (majuscules avant minuscules) grâce à std::map
    for (const auto& paire : comptes_dossiers) 
    {
        std::cout << paire.first << " " << paire.second << "\n";
    }

    int nb_dossiers = static_cast<int>(comptes_dossiers.size());

    // Vérification du débordement :
    // 1. au moins 2 dossiers
    // 2. le dossier le plus grand a au moins 6 fichiers
    // 3. il a au moins 3 fois plus de fichiers que chacun des autres dossiers
    std::string deborde = "AUCUN";
    if (nb_dossiers >= 2) 
    {
        int max_fichiers = 0;
        for (const auto& paire : comptes_dossiers) 
        {
            if (paire.second > max_fichiers) 
            {
                max_fichiers = paire.second;
            }
        }

        if (max_fichiers >= 6) 
        {
            bool trois_fois_plus = true;
            for (const auto& paire : comptes_dossiers) 
            {
                if (paire.second == max_fichiers) 
                {
                    continue;
                }
                if (max_fichiers < 3 * paire.second) 
                {
                    trois_fois_plus = false;
                    break;
                }
            }
            if (trois_fois_plus) 
            {
                deborde = "OUI";
            }
        }
    }

    std::cout << "RACINE " << racine << "\n";
    std::cout << "DOSSIERS " << nb_dossiers << "\n";
    std::cout << "FICHIERS " << total_fichiers << "\n";
    std::cout << "DEBORDE " << deborde << "\n";

    return 0;
}