#include <iostream>
#include <set>
#include <string>

int main() 
{
    int n = 0;
    std::cin >> n;

    int fichiers = 0;
    long long regles = 0;
    long long glue = 0;
    std::set<std::string> dossiers;

    for (int i = 0; i < n; i++) 
    {
        std::string chemin;
        long long lignes = 0;
        std::string genre;

        std::cin >> chemin >> lignes >> genre;

        // On ignore totalement les fichiers PROJET
        if (genre == "PROJET") 
        {
            continue;
        }

        // On compte le fichier et ses lignes
        fichiers++;
        if (genre == "REGLES") 
        {
            regles += lignes;
        } 
        else if (genre == "GLUE") 
        {
            glue += lignes;
        }

        std::string dossier = "";
        size_t pos = chemin.rfind('/');
        if (pos != std::string::npos) 
        {
            dossier = chemin.substr(0, pos);
        }
        dossiers.insert(dossier);
    }

    long long total_lignes = regles + glue;

    std::string rapport;
    if (regles == 0 && glue == 0) 
    {
        rapport = "AUCUN";
    } 
    else if (regles == 0) 
    {
        rapport = "SANS_REGLES";
    } 
    else if (glue == 0) 
    {
        rapport = "SANS_GLUE";
    } 
    else if (glue >= regles) 
    {

        int k = static_cast<int>((glue * 2 + regles) / (2 * regles));
        rapport = "1:" + std::to_string(k);
    } 
    else 
    {

        int k = static_cast<int>((regles * 2 + glue) / (2 * glue));
        rapport = std::to_string(k) + ":1";
    }

    // Choix de la méthode de LECTURE
    std::string lecture;
    if (fichiers == 0) {
        lecture = "AUCUNE";
    } 
    else if (dossiers.size() >= 2) 
    {
        lecture = "PAR_DOSSIERS";
    } 
    else 
    {
        lecture = "BOUT_EN_BOUT";
    }

    // Affichage exact des 7 lignes
    std::cout << "FICHIERS " << fichiers << "\n";
    std::cout << "LIGNES " << total_lignes << "\n";
    std::cout << "REGLES " << regles << "\n";
    std::cout << "GLUE " << glue << "\n";
    std::cout << "RAPPORT " << rapport << "\n";
    std::cout << "DOSSIERS " << dossiers.size() << "\n";
    std::cout << "LECTURE " << lecture << "\n";

    return 0;
}