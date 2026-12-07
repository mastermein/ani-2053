#include <iostream>
#include <string>

int main()
{
    int n = 0;
    std::cin >> n;

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; i++)
    {
        std::string nom;
        std::string etiquette;
        std::string droit, temoin, genre;
        int correction = 0;
        int livraison = 0;
        int fichiers = 0;
        std::string commentaire, reversible, retrait;

        std::cin >> nom
                 >> etiquette >> droit
                 >> etiquette >> temoin
                 >> etiquette >> genre
                 >> etiquette >> correction
                 >> etiquette >> livraison
                 >> etiquette >> fichiers
                 >> etiquette >> commentaire
                 >> etiquette >> reversible
                 >> etiquette >> retrait;

        std::string decision;
        if (droit == "NON")
        {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON")
        {
            decision = "CHERCHER";
        }
        else if (correction > livraison)
        {
            decision = "CONTOURNER_ET_TICKET";
        }
        else
        {
            decision = "DESCENDRE";
        }

        std::cout << nom << " " << decision;

        if (decision == "DESCENDRE")
        {
            descendre++;
        }
        else if (decision == "CHERCHER")
        {
            chercher++;
        }
        else
        {
            contourner++;

            std::string qualite;
            if (commentaire == "NON")
            {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON")
            {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON")
            {
                qualite = "SANS_RETRAIT";
            }
            else
            {
                qualite = "HONNETE";
                honnetes++;
            }

            std::cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            std::cout << " ANNONCER";
        }

        std::cout << "\n";
    }

    std::cout << "DESCENDRE " << descendre << "\n";
    std::cout << "CONTOURNER " << contourner << "\n";
    std::cout << "CHERCHER " << chercher << "\n";
    std::cout << "HONNETES " << honnetes << "\n";

    return 0;
}
