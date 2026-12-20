#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main() 
{
    int n = 0;
    std::cin >> n;

    // Le contrat : (format, propriete) -> etat
    std::map<std::pair<std::string, std::string>, std::string> contrat;
    for (int i = 0; i < n; i++) 
    {
        std::string format, propriete, etat;
        std::cin >> format >> propriete >> etat;
        contrat[{format, propriete}] = etat;
    }

    int m = 0;
    std::cin >> m;

    int portees = 0, definitives = 0, revisables = 0, muettes = 0;
    std::vector<std::string> aDocumenter;

    for (int i = 0; i < m; i++) 
    {
        std::string format, propriete;
        std::cin >> format >> propriete;

        std::string verdict;
        auto it = contrat.find({format, propriete});
        if (it == contrat.end()) 
        {
            verdict = "MUET";
            muettes++;
            if (std::find(aDocumenter.begin(), aDocumenter.end(), format) == aDocumenter.end()) 
            {
                aDocumenter.push_back(format);
            }
        } 
        else if (it->second == "LU") 
        {
            verdict = "PORTE";
            portees++;
        } 
        else if (it->second == "FORMAT_NON") 
        {
            verdict = "PERDU_DEFINITIF";
            definitives++;
        } 
        else 
        {
            verdict = "PERDU_REVISABLE";
            revisables++;
        }

        std::cout << format << " " << propriete << " " << verdict << "\n";
    }

    std::cout << "PORTEES " << portees << "\n";
    std::cout << "DEFINITIVES " << definitives << "\n";
    std::cout << "REVISABLES " << revisables << "\n";
    std::cout << "MUETTES " << muettes << "\n";

    std::cout << "A_DOCUMENTER";
    if (aDocumenter.empty()) 
    {
        std::cout << " AUCUN";
    } 
    else 
    {
        for (const std::string& f : aDocumenter) 
        {
            std::cout << " " << f;
        }
    }
    std::cout << "\n";

    return 0;
}
