#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Piege 
{
    std::string etiquette;
    std::set<std::string> applications;
    long long nb_commentaires = 0;
};

struct Correction 
{
    std::string endroit;
    long long appelants = 0;
};

int main() 
{
    int n = 0;
    if (!(std::cin >> n)) 
    {
        return 0;
    }

    std::vector<std::string> ordre_etiquettes;
    std::map<std::string, Piege> pieges;

    for (int i = 0; i < n; i++) 
    {
        std::string application;
        std::string lieu;
        std::string etiquette;

        std::cin >> application >> lieu >> etiquette;

        if (pieges.find(etiquette) == pieges.end()) 
        {
            ordre_etiquettes.push_back(etiquette);
            pieges[etiquette].etiquette = etiquette;
        }

        pieges[etiquette].applications.insert(application);
        pieges[etiquette].nb_commentaires++;
    }

    int m = 0;
    std::cin >> m;

    // On garde la premiere correction proposee avec le minimum d'appelants pour chaque etiquette
    std::map<std::string, Correction> meilleure_correction;
    std::map<std::string, bool> a_correction;

    for (int j = 0; j < m; j++) 
    {
        std::string etiquette;
        std::string endroit;
        long long appelants = 0;

        std::cin >> etiquette >> endroit >> appelants;

        // Ignore si l'etiquette n'est pas presente dans les commentaires
        if (pieges.find(etiquette) == pieges.end()) 
        {
            continue;
        }

        if (!a_correction[etiquette] || appelants < meilleure_correction[etiquette].appelants) 
        {
            meilleure_correction[etiquette] = {endroit, appelants};
            a_correction[etiquette] = true;
        }
    }

    long long total_bibliotheque = 0;
    long long total_locaux = 0;
    long long commentaires_evites = 0;
    long long casse_total = 0;

    for (const std::string& etiq : ordre_etiquettes) 
    {
        const Piege& p = pieges[etiq];
        int k = static_cast<int>(p.applications.size());

        if (k >= 2) 
        {
            total_bibliotheque++;
            commentaires_evites += p.nb_commentaires;

            if (a_correction[etiq]) 
            {
                const Correction& c = meilleure_correction[etiq];
                std::cout << etiq << " BIBLIOTHEQUE " << k
                          << " CORRIGER " << c.endroit
                          << " CASSE " << c.appelants << "\n";
                casse_total += c.appelants;
            } 
            else 
            {
                std::cout << etiq << " BIBLIOTHEQUE " << k
                          << " CORRIGER AUCUN\n";
            }
        } 
        else 
        {
            total_locaux++;
            std::cout << etiq << " LOCAL " << k << "\n";
        }
    }

    std::cout << "BIBLIOTHEQUE " << total_bibliotheque << "\n";
    std::cout << "LOCAUX " << total_locaux << "\n";
    std::cout << "COMMENTAIRES_EVITES " << commentaires_evites << "\n";
    std::cout << "CASSE_TOTAL " << casse_total << "\n";

    return 0;
}
