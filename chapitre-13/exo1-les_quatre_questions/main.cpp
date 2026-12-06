#include <iostream>
#include <string>
#include <vector>


int main()
{
    // Ligne 1 : COUTS c1 c2 c3 c4
    std::string mot;
    int cout_question[4];
    std::cin >> mot >> cout_question[0] >> cout_question[1]
        >> cout_question[2] >> cout_question[3];

    // Ligne 2 : nombre de defauts
    int n = 0;
    std::cin >> n;

    int chezVous = 0;
    int enDessous = 0;
    int total = 0;
    std::vector<std::string> plusDUneHeure;

    for (int i = 0; i < n; i++)
    {
        // nom ARRIVE a LU l AILLEURS e TEMOIN t
        std::string nom, etiquette, arrive, lu, ailleurs, temoin;
        std::cin >> nom >> etiquette >> arrive
            >> etiquette >> lu
            >> etiquette >> ailleurs
            >> etiquette >> temoin;

        bool chezNous = false;
        int questions = 0;

        if (arrive == "NON")
        {
            chezNous = true;
            questions = 1;
        }
        else if (lu == "NON")
        {
            chezNous = false;
            questions = 2;
        }
        else if (ailleurs == "ECHOUE")
        {
            chezNous = false;
            questions = 3;
        }
        else
        {
            questions = 4;
            chezNous = (temoin == "NE_REPRODUIT_PAS");
        }

        // Minutes : somme des couts des questions posees seulement
        int minutes = 0;
        for (int k = 0; k < questions; k++)
        {
            minutes += cout_question[k];
        }

        std::cout << nom << " " << (chezNous ? "CHEZ_VOUS" : "EN_DESSOUS")
             << " " << questions << " " << minutes << "\n";

        if (chezNous)
        {
            chezVous++;
        }
        else
        {
            enDessous++;
        }
        total += minutes;

        if (minutes > 60)
        {
            plusDUneHeure.push_back(nom);
        }
    }

    std::cout << "CHEZ_VOUS " << chezVous << "\n";
    std::cout << "EN_DESSOUS " << enDessous << "\n";
    std::cout << "MINUTES " << total << "\n";

    std::cout << "PLUS_D_UNE_HEURE";
    if (plusDUneHeure.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (const std::string& nom : plusDUneHeure)
        {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";

    return 0;
}

