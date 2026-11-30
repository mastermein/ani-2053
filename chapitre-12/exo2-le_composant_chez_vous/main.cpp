#include <iostream>
#include <string>

// Le composant : il décide, mais n'écrit jamais lui-même.
class Autosave
{
public:
    explicit Autosave(long long intervalle) : mIntervalle(intervalle) {}

    // La planche vient de changer. On ne touche pas au temps écoulé.
    void Touch() { mChange = true; }

    // Du temps passe. Un temps nul ou négatif est ignoré, mais on pose quand même la question.
    bool Tick(long long d)
    {
        if (d > 0)
            mEcoule += d;
        return mChange && mEcoule >= mIntervalle;
    }

    // Une écriture a réussi : on repart de zéro.
    void Saved()
    {
        mChange = false;
        mEcoule = 0;
    }

    bool EnAttente() const { return mChange; }

private:
    long long mIntervalle;
    long long mEcoule = 0;
    bool mChange = false;
};

int main()
{
    std::string motIntervalle, motDocument, chemin;
    long long intervalle = 1;
    std::cin >> motIntervalle >> intervalle >> motDocument >> chemin;

    Autosave autosave(intervalle);
    long long t = 0;        // l'instant courant
    bool disqueOk = true;   // au départ, le disque est OK
    int sauvegardes = 0;
    int echecs = 0;

    std::string commande;
    while (std::cin >> commande)
    {
        if (commande == "TOUCH")
        {
            autosave.Touch();
        }
        else if (commande == "TICK")
        {
            long long d = 0;
            std::cin >> d;
            if (d > 0)
                t += d;
            if (autosave.Tick(d))
            {
                // La glue écrit le secours.
                if (disqueOk)
                {
                    std::cout << t << " SECOURS\n";
                    ++sauvegardes;
                    autosave.Saved();
                }
                else
                {
                    std::cout << t << " ECHEC\n";
                    ++echecs;
                }
            }
        }
        else if (commande == "CTRL_S")
        {
            if (disqueOk)
            {
                std::cout << t << " MANUELLE\n";
                autosave.Saved();
            }
            else
            {
                std::cout << t << " MANUELLE_ECHEC\n";
                ++echecs;
            }
        }
        else if (commande == "DISQUE")
        {
            std::string etat;
            std::cin >> etat;
            disqueOk = (etat == "OK");
        }
    }

    std::string secours = (chemin == "-") ? "planche-sans-nom.nkref" : chemin;
    secours += ".auto";

    std::cout << "SAUVEGARDES " << sauvegardes << "\n";
    std::cout << "ECHECS " << echecs << "\n";
    std::cout << "EN_ATTENTE " << (autosave.EnAttente() ? "OUI" : "NON") << "\n";
    std::cout << "SECOURS_NOM " << secours << "\n";
    return 0;
}

