#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() 
{
    std::vector<std::string> membres_ordre;
    std::set<std::string> membres_vus;

    std::vector<std::string> promesses_ordre;
    std::set<std::string> promesses_vues;

    std::set<std::string> appelants_vus;
    bool appel_moteur = false;
    std::set<std::string> applications_vues;

    long long corps_evites = 0;

    std::string type;
    while (std::cin >> type) 
    {
        if (type == "MEMBRE") 
        {
            std::string nom;
            std::cin >> nom;
            if (membres_vus.insert(nom).second) 
            {
                membres_ordre.push_back(nom);
            }
        } 
        else if (type == "METHODE") 
        {
            std::string nom;
            std::string visibilite;
            std::cin >> nom >> visibilite;
            if (visibilite == "PUBLIQUE") 
            {
                if (promesses_vues.insert(nom).second) 
                {
                    promesses_ordre.push_back(nom);
                }
            }
        } 
        else if (type == "CORPS") 
        {
            std::string nom;
            long long nb_lignes = 0;
            std::cin >> nom >> nb_lignes;
            corps_evites += nb_lignes;
        } 
        else if (type == "APPEL") 
        {
            std::string chemin;
            std::cin >> chemin;
            appelants_vus.insert(chemin);

            if (chemin.rfind("Engine/", 0) == 0 || chemin.rfind("Kernel/", 0) == 0) 
            {
                appel_moteur = true;
            } 
            else if (chemin.rfind("Applications/", 0) == 0) 
            {
                size_t debut = std::string("Applications/").size();
                size_t slash = chemin.find('/', debut);
                if (slash != std::string::npos) 
                {
                    std::string app = chemin.substr(debut, slash - debut);
                    applications_vues.insert(app);
                }
            }
        }
    }

    // Ligne 1 : POSSEDE
    std::cout << "POSSEDE " << membres_ordre.size();
    for (const auto& m : membres_ordre) 
    {
        std::cout << " " << m;
    }
    std::cout << "\n";

    // Ligne 2 : APPELE PAR
    std::cout << "APPELE PAR ";
    if (appelants_vus.empty()) 
    {
        std::cout << "PERSONNE\n";
    } 
    else if (appel_moteur) 
    {
        std::cout << "MOTEUR\n";
    } 
    else if (applications_vues.size() == 1) 
    {
        std::cout << "UNE_APPLICATION " << *applications_vues.begin() << "\n";
    } 
    else 
    {
        std::cout << "APPLICATIONS " << applications_vues.size() << "\n";
    }

    // Ligne 3 : APPELANTS
    std::cout << "APPELANTS " << appelants_vus.size() << "\n";

    // Ligne 4 : PROMET
    std::cout << "PROMET " << promesses_ordre.size();
    for (const auto& p : promesses_ordre) 
    {
        std::cout << " " << p;
    }
    std::cout << "\n";

    // Ligne 5 : CORPS_EVITES
    std::cout << "CORPS_EVITES " << corps_evites << "\n";

    // Ligne 6 : VERDICT (plus de 3 membres -> RICHE, sinon -> SIMPLE)
    std::string verdict = (membres_ordre.size() > 3) ? "RICHE" : "SIMPLE";
    std::cout << "VERDICT " << verdict << "\n";

    return 0;
}
