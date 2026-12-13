#include <iostream>
#include <string>
#include <vector>

struct Manque 
{
    std::string nom;
    std::string verdict;
};

int main() 
{
    int n = 0;
    if (!(std::cin >> n)) 
    {
        return 0;
    }

    std::vector<Manque> maintenant;
    std::vector<Manque> decouper;
    std::vector<Manque> en_passant;
    std::vector<Manque> jamais;

    long long offerts = 0;
    long long dettes = 0;
    long long ecartes = 0;

    for (int i = 0; i < n; i++) 
    {
        std::string ligne_type;
        std::cin >> ligne_type;

        if (ligne_type == "QUESTION") 
        {
            std::string nom;
            std::string reponse;
            std::string valeur;
            std::string cout;
            std::cin >> nom >> reponse >> valeur >> cout;

            if (reponse != "NON") 
            {
                offerts++;
            } else 
            {
                std::string verdict;
                if (valeur == "FORTE" && cout == "FAIBLE") 
                {
                    verdict = "MAINTENANT";
                    maintenant.push_back({nom, verdict});
                } 
                else if (valeur == "FORTE" && cout == "ELEVE") 
                {
                    verdict = "DECOUPER";
                    decouper.push_back({nom, verdict});
                } 
                else if (valeur == "FAIBLE" && cout == "FAIBLE") 
                {
                    verdict = "EN_PASSANT";
                    en_passant.push_back({nom, verdict});
                } 
                else 
                {
                    verdict = "JAMAIS";
                    jamais.push_back({nom, verdict});
                }
            }
        } 
        else if (ligne_type == "DETTE") 
        {
            std::string nom;
            std::cin >> nom;
            dettes++;
        } 
        else if (ligne_type == "REECRITURE" || ligne_type == "ENVIE" || ligne_type == "CHOIX") 
        {
            std::string nom;
            std::cin >> nom;
            ecartes++;
        }
    }

    for (const auto& m : maintenant) 
    {
        std::cout << m.nom << " " << m.verdict << "\n";
    }
    for (const auto& m : decouper) 
    {
        std::cout << m.nom << " " << m.verdict << "\n";
    }
    for (const auto& m : en_passant) 
    {
        std::cout << m.nom << " " << m.verdict << "\n";
    }
    for (const auto& m : jamais) {
        std::cout << m.nom << " " << m.verdict << "\n";
    }

    long long manques = static_cast<long long>(
        maintenant.size() + decouper.size() + en_passant.size() + jamais.size()
    );

    std::string liste;
    if (manques == 0) {
        liste = "VIDE";
    } 
    else if (manques >= 3 && jamais.empty()) 
    {
        liste = "SANS_REFUS";
    } 
    else 
    {
        liste = "DECIDEE";
    }

    std::cout << "OFFERTS " << offerts << "\n";
    std::cout << "MANQUES " << manques << "\n";
    std::cout << "DETTES " << dettes << "\n";
    std::cout << "ECARTES " << ecartes << "\n";
    std::cout << "LISTE " << liste << "\n";

    return 0;
}
