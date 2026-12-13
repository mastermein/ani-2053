#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() 
{
    std::vector<long long> minutes;
    std::vector<std::string> actions;

    long long minute = 0;
    std::string action;
    while (std::cin >> minute >> action) 
    {
        minutes.push_back(minute);
        actions.push_back(action);
        if (action == "FIN") 
        {
            break;
        }
    }

    std::map<std::string, long long> durees;
    durees["MESURE"] = 0;
    durees["CARTE"] = 0;
    durees["LISTE"] = 0;
    durees["PROPOSITION"] = 0;
    durees["SOURCE"] = 0;

    std::map<std::string, int> premiere_apparition;
    bool carte_deja_vue = false;
    long long source_avant_carte = 0;

    for (size_t i = 0; i + 1 < actions.size(); i++) 
    {
        const std::string& act = actions[i];
        long long delta = minutes[i + 1] - minutes[i];

        if (durees.find(act) != durees.end()) 
        {
            durees[act] += delta;
        }

        if (premiere_apparition.find(act) == premiere_apparition.end()) 
        {
            premiere_apparition[act] = static_cast<int>(i);
        }

        if (act == "CARTE") 
        {
            carte_deja_vue = true;
        } else if (act == "SOURCE" && !carte_deja_vue) 
        {
            source_avant_carte += delta;
        }
    }

    int livrables = 0;
    const std::string quatre_pas[4] = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};
    for (int i = 0; i < 4; i++) {
        if (premiere_apparition.find(quatre_pas[i]) != premiere_apparition.end()) 
        {
            livrables++;
        }
    }

    long long temps = 0;
    if (minutes.size() >= 2) 
    {
        temps = minutes.back() - minutes.front();
    }

    // Ordre des 5 regles de verdict :
    // 1. LIVRABLES < 4 -> INCOMPLET
    // 2. premieres apparitions pas dans l'ordre MESURE, CARTE, LISTE, PROPOSITION -> DESORDRE
    // 3. SOURCE_AVANT_CARTE > 0 -> SOURCE_TROP_TOT
    // 4. TEMPS > 120 -> HORS_TEMPS
    // 5. sinon -> METHODE_TENUE
    std::string verdict = "METHODE_TENUE";

    if (livrables < 4) 
    {
        verdict = "INCOMPLET";
    } else {
        int pos_mesure = premiere_apparition["MESURE"];
        int pos_carte = premiere_apparition["CARTE"];
        int pos_liste = premiere_apparition["LISTE"];
        int pos_prop = premiere_apparition["PROPOSITION"];

        if (!(pos_mesure < pos_carte && pos_carte < pos_liste && pos_liste < pos_prop)) 
        {
            verdict = "DESORDRE";
        }
        else if (source_avant_carte > 0) 
        {
            verdict = "SOURCE_TROP_TOT";
        } 
        else if (temps > 120) 
        {
            verdict = "HORS_TEMPS";
        }
    }

    std::cout << "MESURE " << durees["MESURE"] << "\n";
    std::cout << "CARTE " << durees["CARTE"] << "\n";
    std::cout << "LISTE " << durees["LISTE"] << "\n";
    std::cout << "PROPOSITION " << durees["PROPOSITION"] << "\n";
    std::cout << "SOURCE " << durees["SOURCE"] << "\n";
    std::cout << "SOURCE_AVANT_CARTE " << source_avant_carte << "\n";
    std::cout << "LIVRABLES " << livrables << "\n";
    std::cout << "TEMPS " << temps << "\n";
    std::cout << "VERDICT " << verdict << "\n";

    return 0;
}
