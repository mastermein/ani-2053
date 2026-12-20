#include <deque>
#include <iostream>
#include <string>
#include <vector>

int main() 
{
    long long profondeur = 0, courante = 0;
    std::cin >> profondeur >> courante;

    std::deque<long long> passe;     // du plus vieux au plus recent
    std::vector<long long> futur;    // le dernier element est le plus proche
    long long dernierGeste = 0;
    long long empiles = 0, fusionnes = 0, oublies = 0;

    std::string ordre;
    while (std::cin >> ordre) 
    {
        if (ordre == "AVANT") 
        {
            long long g = 0;
            std::cin >> g;

            if (g != 0 && g == dernierGeste && !passe.empty()) 
            {
                fusionnes++;                 // meme geste : rien a empiler
            } 
            else 
            {
                dernierGeste = g;
                passe.push_back(courante);
                empiles++;
                futur.clear();
                while ((long long)passe.size() > profondeur) 
                {
                    passe.pop_front();       // on oublie le plus vieux
                    oublies++;
                }
            }
        } 
        else if (ordre == "POSER") 
        {
            std::cin >> courante;
        } 
        else if (ordre == "FIN") 
        {
            dernierGeste = 0;
        } 
        else if (ordre == "ANNULER") 
        {
            if (passe.empty()) 
            {
                std::cout << "ANNULER RIEN\n";
            } 
            else 
            {
                futur.push_back(courante);
                courante = passe.back();
                passe.pop_back();
                dernierGeste = 0;
                std::cout << "ANNULER " << courante << "\n";
            }
        } 
        else if (ordre == "REFAIRE") 
        {
            if (futur.empty()) 
            {
                std::cout << "REFAIRE RIEN\n";
            } 
            else 
            {
                passe.push_back(courante);   // rien n'est oublie ici
                courante = futur.back();
                futur.pop_back();
                dernierGeste = 0;
                std::cout << "REFAIRE " << courante << "\n";
            }
        } 
        else if (ordre == "VIDER") 
        {
            passe.clear();
            futur.clear();
            dernierGeste = 0;
        }
    }

    std::cout << "VALEUR " << courante << "\n";
    std::cout << "PASSES " << passe.size() << "\n";
    std::cout << "FUTURS " << futur.size() << "\n";
    std::cout << "EMPILES " << empiles << "\n";
    std::cout << "FUSIONNES " << fusionnes << "\n";
    std::cout << "OUBLIES " << oublies << "\n";

    return 0;
}
