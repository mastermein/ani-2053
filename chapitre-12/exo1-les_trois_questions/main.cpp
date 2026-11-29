#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Vrai si le mot "m" se trouve dans la liste "liste".
static bool contient(const std::vector<std::string>& liste, const std::string& m)
{
    return std::find(liste.begin(), liste.end(), m) != liste.end();
}

// Vrai si au moins un mot de "choix" se trouve dans les besoins.
static bool aBesoinDe(const std::vector<std::string>& besoins,
                      const std::vector<std::string>& choix)
{
    for (const std::string& c : choix)
        if (contient(besoins, c))
            return true;
    return false;
}

int main()
{
    // Ligne 1 : INTOUCHABLES k x1 ... xk
    std::string mot;
    int k = 0;
    std::cin >> mot >> k;
    std::vector<std::string> intouchables(k);
    for (int i = 0; i < k; ++i)
        std::cin >> intouchables[i];

    // Ligne 2 : n
    int n = 0;
    std::cin >> n;

    const std::vector<std::string> besoinsGlue = {"FENETRE", "SOURIS", "CLAVIER", "GPU"};
    const std::vector<std::string> besoinsDecouper = {"DISQUE", "HORLOGE", "RESEAU"};

    int purs = 0;
    int aRevoir = 0;
    int filetsAPoser = 0;
    std::vector<std::string> prets;

    for (int i = 0; i < n; ++i)
    {
        std::string nom;
        int b = 0;
        std::cin >> nom >> b;
        std::vector<std::string> besoins(b);
        for (int j = 0; j < b; ++j)
            std::cin >> besoins[j];

        int t = 0;
        std::cin >> t;
        std::vector<std::string> parties(t);
        for (int j = 0; j < t; ++j)
            std::cin >> parties[j];

        int e = 0;
        std::cin >> e;

        // 1) Où cela vit-il ? La première règle qui convient gagne.
        std::string lieu;
        if (aBesoinDe(besoins, besoinsGlue))
            lieu = "GLUE";
        else if (aBesoinDe(besoins, besoinsDecouper))
            lieu = "DECOUPER";
        else
            lieu = "FICHIER_PUR";

        // 2) Qu'est-ce qu'on ne touche pas ? Seules les parties modifiées comptent.
        std::string touche = "INTACT";
        for (const std::string& p : parties)
        {
            if (contient(intouchables, p))
            {
                touche = "REVOIR " + p;
                break;
            }
        }

        // 3) Comment saura-t-on qu'on n'a rien cassé ?
        std::string filet = (e == 0) ? "FILET_D_ABORD" : "FILET_EXISTANT";

        std::cout << nom << " " << lieu << " " << touche << " " << filet << "\n";

        if (lieu == "FICHIER_PUR")
            ++purs;
        if (touche != "INTACT")
            ++aRevoir;
        if (filet == "FILET_D_ABORD")
            ++filetsAPoser;
        if (touche == "INTACT" && filet == "FILET_EXISTANT")
            prets.push_back(nom);
    }

    std::cout << "PURS " << purs << "\n";
    std::cout << "A_REVOIR " << aRevoir << "\n";
    std::cout << "FILETS_A_POSER " << filetsAPoser << "\n";

    if (prets.empty())
    {
        std::cout << "PRETS AUCUN\n";
    }
    else
    {
        std::cout << "PRETS";
        for (const std::string& p : prets)
            std::cout << " " << p;
        std::cout << "\n";
    }
    return 0;
}

