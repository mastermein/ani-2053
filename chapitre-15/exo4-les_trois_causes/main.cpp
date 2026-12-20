#include <iostream>
#include <string>

int main() 
{
    int n = 0;
    std::cin >> n;

    int format = 0, exportateur = 0, chargeur = 0, inexplique = 0, aVerifier = 0;
    long long questions = 0;

    // Ce que chaque question fait quand elle arrete la lecture
    const std::string causeNon[3]  = {"FORMAT", "EXPORTATEUR", "CHARGEUR"};
    const std::string actionNon[3] = {"CHANGER_DE_FORMAT", "PARLER_A_L_ARTISTE", "CORRIGER_LE_CHARGEUR"};
    const std::string actionInconnu[3] = {"LIRE_LA_NORME", "OUVRIR_LES_OCTETS", "LIRE_LE_CHARGEUR"};

    for (int i = 0; i < n; i++) 
    {
        std::string propriete, r[3];
        std::cin >> propriete >> r[0] >> r[1] >> r[2];

        std::string cause = "INEXPLIQUE";
        std::string action = "CHERCHER_AILLEURS";
        int q = 3;

        for (int k = 0; k < 3; k++) 
        {
            if (r[k] == "NON") 
            {
                cause = causeNon[k];
                action = actionNon[k];
                q = k + 1;
                break;
            }
            if (r[k] == "?") 
            {
                cause = "A_VERIFIER";
                action = actionInconnu[k];
                q = k + 1;
                break;
            }
        }

        if (cause == "FORMAT") format++;
        else if (cause == "EXPORTATEUR") exportateur++;
        else if (cause == "CHARGEUR") chargeur++;
        else if (cause == "A_VERIFIER") aVerifier++;
        else inexplique++;

        questions += q;
        std::cout << propriete << " " << cause << " " << action << " " << q << "\n";
    }

    std::cout << "FORMAT " << format << "\n";
    std::cout << "EXPORTATEUR " << exportateur << "\n";
    std::cout << "CHARGEUR " << chargeur << "\n";
    std::cout << "INEXPLIQUE " << inexplique << "\n";
    std::cout << "A_VERIFIER " << aVerifier << "\n";
    std::cout << "QUESTIONS " << questions << "\n";
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << format + exportateur << "\n";

    return 0;
}
