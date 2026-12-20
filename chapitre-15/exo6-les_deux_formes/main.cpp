#include <iostream>
#include <set>
#include <string>

int main() 
{
    long long elements = 0, taille = 0;
    std::cin >> elements >> taille;

    int m = 0;
    std::cin >> m;

    long long totalInverse = 0, totalInstantane = 0;
    long long plusCheres = 0;
    std::set<std::string> genres;

    for (int i = 0; i < m; i++) 
    {
        std::string op;
        std::cin >> op;

        long long k = 0;
        if (op != "REORDONNER") std::cin >> k;

        long long inverse = 0;
        if (op == "DEPLACER")        inverse = 8 + 4 * k;
        else if (op == "TOURNER")    inverse = 4 + 4 * k;
        else if (op == "REORDONNER") inverse = 8;
        else if (op == "SUPPRIMER")  inverse = k * (taille + 4);
        else if (op == "RANGER")     inverse = 12 * k;
        else if (op == "AJOUTER")    inverse = 4 * k;

        // l'instantane se calcule sur l'etat d'AVANT l'operation
        long long instantane = elements * taille;

        bool inverseGagne = inverse < instantane;
        if (!inverseGagne) plusCheres++;

        std::cout << op << " INVERSE " << inverse
                  << " INSTANTANE " << instantane
                  << " RETENU " << (inverseGagne ? "INVERSE" : "INSTANTANE") << "\n";

        totalInverse += inverse;
        totalInstantane += instantane;
        genres.insert(op);

        // le nombre d'elements change pour les operations suivantes
        if (op == "SUPPRIMER") elements -= k;
        else if (op == "AJOUTER") elements += k;
    }

    std::cout << "TOTAL_INVERSE " << totalInverse << "\n";
    std::cout << "TOTAL_INSTANTANE " << totalInstantane << "\n";
    std::cout << "INVERSES_A_ECRIRE " << genres.size() << "\n";
    std::cout << "PLUS_CHERES " << plusCheres << "\n";
    std::cout << "ELEMENTS " << elements << "\n";

    return 0;
}
