#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Dit si un coin de face ("a", "a/b", "a//c", "a/b/c") porte un numero d'UV
bool coinAUneUV(const std::string& coin) 
{
    std::size_t p1 = coin.find('/');
    if (p1 == std::string::npos) return false;      // "a" : pas d'UV
    std::size_t p2 = coin.find('/', p1 + 1);
    std::string b;
    if (p2 == std::string::npos) b = coin.substr(p1 + 1);          // "a/b"
    else b = coin.substr(p1 + 1, p2 - p1 - 1);                      // "a/b/c" ou "a//c"
    return !b.empty();
}

int main() 
{
    long long sommets = 0, uv = 0, normales = 0, faces = 0, triangles = 0;
    bool uvUtilisees = false;
    std::vector<std::string> objets;

    std::string ligne;
    while (std::getline(std::cin, ligne)) 
    {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();

        std::istringstream flux(ligne);
        std::string mot;
        if (!(flux >> mot)) continue;   // ligne vide

        if (mot == "v") 
        {
            sommets++;
        } 
        else if (mot == "vt") 
        {
            uv++;
        } 
        else if (mot == "vn") 
        {
            normales++;
        } 
        else if (mot == "f") 
        {
            faces++;
            long long coins = 0;
            std::string coin;
            while (flux >> coin) 
            {
                coins++;
                if (coinAUneUV(coin)) uvUtilisees = true;
            }
            if (coins >= 3) triangles += coins - 2;
        } 
        else if (mot == "o") 
        {
            std::string nom;
            flux >> nom;
            objets.push_back(nom);
        }
        // tout le reste est ignore
    }

    std::cout << "SOMMETS " << sommets << "\n";
    std::cout << "UV " << uv << "\n";
    std::cout << "NORMALES " << normales << "\n";
    std::cout << "FACES " << faces << "\n";
    std::cout << "TRIANGLES " << triangles << "\n";
    std::cout << "UV_UTILISEES " << (uvUtilisees ? "OUI" : "NON") << "\n";

    std::cout << "OBJETS " << objets.size();
    for (const std::string& nom : objets) std::cout << " " << nom;
    std::cout << "\n";

    return 0;
}
