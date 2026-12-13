#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Calcul 
{
    std::string nom;
    int count = 0;
};

int main() 
{
    std::set<std::string> offres;
    std::vector<std::string> ordre_calculs;
    std::map<std::string, int> comptes_calculs;
    long long appels = 0;

    std::string mot1;
    while (std::cin >> mot1) 
    {
        if (mot1 == "OFFRE") 
        {
            std::string nom;
            std::cin >> nom;
            offres.insert(nom);
        } else {
            // Format : <lieu> <CALCULE|APPELLE> <nom>
            // Le lieu peut contenir un espace apres ':' comme dans "Viseur.cpp: 60"
            std::string lieu;
            std::cin >> lieu;
            if (!lieu.empty() && lieu.back() == ':') 
            {
                std::string suite_lieu;
                std::cin >> suite_lieu;
                lieu += " " + suite_lieu;
            }

            std::string action;
            std::string nom;
            std::cin >> action >> nom;

            if (action == "CALCULE") 
            {
                if (comptes_calculs.find(nom) == comptes_calculs.end()) 
                {
                    ordre_calculs.push_back(nom);
                }
                comptes_calculs[nom]++;
            } 
            else if (action == "APPELLE") 
            {
                appels++;
            }
        }
    }

    long long manques = 0;
    long long doublons = 0;
    std::string premier_manque = "AUCUN";
    int max_count_manque = 0;

    for (const std::string& nom : ordre_calculs) 
    {
        int k = comptes_calculs[nom];
        bool est_offert = (offres.find(nom) != offres.end());

        if (est_offert) 
        {
            std::cout << nom << " DOUBLON " << k << "\n";
            doublons++;
        } 
        else 
        {
            std::cout << nom << " MANQUE " << k << "\n";
            manques++;
            // Strictement superieur : en cas d'egalite, on garde la premiere apparition
            if (k > max_count_manque) 
            {
                max_count_manque = k;
                premier_manque = nom;
            }
        }
    }

    std::cout << "APPELS " << appels << "\n";
    std::cout << "MANQUES " << manques << "\n";
    std::cout << "DOUBLONS " << doublons << "\n";
    std::cout << "PREMIER_MANQUE " << premier_manque << "\n";

    return 0;
}
