#include <iomanip>
#include <iostream>

int main() 
{
    long long taille = 0, profondeur = 0, budget = 0;
    std::cin >> taille >> profondeur >> budget;

    const long long MIO = 1048576;
    long long planches = 0;

    long long n;
    while (std::cin >> n) 
    {
        long long cout_ = taille * n * profondeur;

        // arrondi au centieme, moitie vers le haut, en calcul entier
        long long centiemes = (cout_ * 100 + MIO / 2) / MIO;

        std::cout << n << " COUT " << cout_ << " MIO "
                  << centiemes / 100 << "."
                  << std::setw(2) << std::setfill('0') << centiemes % 100
                  << " VERDICT " << (cout_ <= budget ? "INSTANTANE" : "INVERSE")
                  << "\n";

        planches++;
    }

    long long parElement = taille * profondeur;

    std::cout << "PLANCHES " << planches << "\n";
    std::cout << "PAR_ELEMENT " << parElement << "\n";
    std::cout << "SEUIL " << budget / parElement << "\n";

    return 0;
}
