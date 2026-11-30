#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Les fautes qu'une variante peut porter.
struct Fautes
{
    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;
    bool secoursEstDoc = false;
    bool secoursFixe = false;
    bool sansNomVide = false;

    bool Aucune() const
    {
        return !(sansSalete || depuisModif || savedGardeTemps || savedGardeSalete || strict ||
                 zeroIgnore || negatifCompte || secoursEstDoc || secoursFixe || sansNomVide);
    }
};

// Le composant de sauvegarde automatique, avec ses fautes possibles.
class Composant
{
public:
    Composant(long long intervalle, const Fautes& f) : mIntervalle(intervalle), mF(f) {}

    void Touch()
    {
        mChange = true;
        if (mF.depuisModif)
            mEcoule = 0;
    }

    bool Tick(long long d)
    {
        if (mF.zeroIgnore && d <= 0)
            return false;
        if (d > 0 || (mF.negatifCompte && d < 0))
            mEcoule += d;
        bool assezLong = mF.strict ? (mEcoule > mIntervalle) : (mEcoule >= mIntervalle);
        bool sale = mF.sansSalete ? true : mChange;
        return sale && assezLong;
    }

    void Saved()
    {
        if (!mF.savedGardeTemps)
            mEcoule = 0;
        if (!mF.savedGardeSalete)
            mChange = false;
    }

    std::string Secours(const std::string& doc) const
    {
        if (mF.secoursFixe)
            return "secours.nkref.auto";
        if (mF.secoursEstDoc)
            return doc;
        if (doc.empty())
            return mF.sansNomVide ? "" : "planche-sans-nom.nkref.auto";
        return doc + ".auto";
    }

private:
    long long mIntervalle;
    Fautes mF;
    long long mEcoule = 0;
    bool mChange = false;
};

// Vrai si aucun des k appels Tick(1) ne répond vrai.
static bool jamaisVrai(Composant& c, int k)
{
    bool vu = false;
    for (int i = 0; i < k; ++i)
        if (c.Tick(1))
            vu = true;
    return !vu;
}

// Passe les neuf tests, rend les numéros de ceux qui échouent.
static std::vector<int> passerLesTests(const Fautes& f)
{
    std::vector<int> echecs;
    const std::string chemin = "D:/planches/personnages.nkref";

    // Test 1
    {
        Composant c(60, f);
        if (!jamaisVrai(c, 3600))
            echecs.push_back(1);
    }
    // Tests 2 et 3
    {
        Composant c(60, f);
        c.Touch();
        if (!jamaisVrai(c, 59))
            echecs.push_back(2);
        if (!c.Tick(1))
            echecs.push_back(3);
    }
    // Tests 4 et 5
    {
        Composant c(60, f);
        c.Touch();
        for (int i = 0; i < 60; ++i)
            c.Tick(1);
        c.Saved();
        if (!jamaisVrai(c, 120))
            echecs.push_back(4);
        c.Touch();
        if (!c.Tick(0))
            echecs.push_back(5);
    }
    // Test 6
    {
        Composant c(10, f);
        c.Touch();
        c.Saved();
        if (!jamaisVrai(c, 100))
            echecs.push_back(6);
    }
    // Tests 7, 8 et 9
    {
        Composant c(60, f);
        std::string s = c.Secours(chemin);
        if (s == chemin)
            echecs.push_back(7);
        if (s.compare(0, chemin.size(), chemin) != 0)
            echecs.push_back(8);
        if (c.Secours("").empty())
            echecs.push_back(9);
    }
    return echecs;
}

int main()
{
    std::string ligne;
    int detectes = 0;
    int nonDetectes = 0;
    std::vector<std::string> angleMort;

    while (std::getline(std::cin, ligne))
    {
        std::istringstream flux(ligne);
        std::string nom;
        if (!(flux >> nom))
            continue; // ligne vide

        Fautes f;
        std::string mot;
        while (flux >> mot)
        {
            if (mot == "SANS_SALETE") f.sansSalete = true;
            else if (mot == "DEPUIS_MODIF") f.depuisModif = true;
            else if (mot == "SAVED_GARDE_TEMPS") f.savedGardeTemps = true;
            else if (mot == "SAVED_GARDE_SALETE") f.savedGardeSalete = true;
            else if (mot == "STRICT") f.strict = true;
            else if (mot == "ZERO_IGNORE") f.zeroIgnore = true;
            else if (mot == "NEGATIF_COMPTE") f.negatifCompte = true;
            else if (mot == "SECOURS_EST_DOC") f.secoursEstDoc = true;
            else if (mot == "SECOURS_FIXE") f.secoursFixe = true;
            else if (mot == "SANS_NOM_VIDE") f.sansNomVide = true;
        }

        std::vector<int> echecs = passerLesTests(f);

        std::cout << nom;
        if (echecs.empty())
        {
            std::cout << " PASSE\n";
        }
        else
        {
            std::cout << " ECHOUE";
            for (int n : echecs)
                std::cout << " " << n;
            std::cout << "\n";
        }

        // Une variante saine ne compte nulle part.
        if (!f.Aucune())
        {
            if (echecs.empty())
            {
                ++nonDetectes;
                angleMort.push_back(nom);
            }
            else
            {
                ++detectes;
            }
        }
    }

    std::cout << "DETECTES " << detectes << "\n";
    std::cout << "NON_DETECTES " << nonDetectes << "\n";
    if (angleMort.empty())
    {
        std::cout << "ANGLE_MORT AUCUN\n";
    }
    else
    {
        std::cout << "ANGLE_MORT";
        for (const std::string& n : angleMort)
            std::cout << " " << n;
        std::cout << "\n";
    }
    return 0;
}

