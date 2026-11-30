#include <iostream>
#include <string>
#include <vector>

struct Evenement
{
    long long seconde;
    std::string quoi;
};

// Tout ce que la séance fait évoluer.
struct Etat
{
    bool naif = true;
    long long intervalle = 1;
    std::string document;          // le document de départ
    std::string courant;           // le chemin courant de l'outil
    bool etoile = false;           // l'étoile du titre
    long long total = 0;           // nombre total de changements
    long long dansDocument = 0;    // changements que contient le fichier du document de départ
    long long ecoule = 0;          // temps écoulé du composant (E)
    bool change = false;           // drapeau "changé" du composant
};

// Le secours s'écrit : la seule différence entre NAIF et SEPARE est ici.
static void ecrireSecours(Etat& e, long long seconde)
{
    std::string chemin = e.courant + ".auto";
    std::cout << seconde << " AUTO " << chemin << " " << e.total << "\n";
    if (e.naif)
    {
        // La fonction d'enregistrement de la glue détourne le document.
        e.courant = chemin;
        e.etoile = false;
    }
    e.change = false;
    e.ecoule = 0;
}

// Joue les Tick(1) des secondes a à b (incluses), sans aucun événement entre elles.
static void ticksSansEvenement(Etat& e, long long a, long long b)
{
    if (a > b)
        return;
    long long nombre = b - a + 1;
    if (!e.change)
    {
        e.ecoule += nombre;
        return;
    }
    // Le k-ième Tick(1) est celui qui atteint l'intervalle.
    long long k = e.intervalle - e.ecoule;
    if (k < 1)
        k = 1;
    if (k <= nombre)
    {
        ecrireSecours(e, a + k - 1);
        e.ecoule = nombre - k; // les ticks restants recommencent à compter
    }
    else
    {
        e.ecoule += nombre;
    }
}

int main()
{
    Etat e;
    std::string mot, mode, chemin;
    std::cin >> mot >> mode;
    e.naif = (mode == "NAIF");
    std::cin >> mot >> e.intervalle;
    std::cin >> mot >> chemin;
    e.document = chemin;
    e.courant = chemin;

    std::vector<Evenement> evenements;
    long long s = 0;
    std::string quoi;
    while (std::cin >> s >> quoi)
        evenements.push_back({s, quoi});

    long long dernierTick = 0; // la seconde 0 n'a pas de Tick
    long long finSeconde = 0;

    std::size_t i = 0;
    bool fini = false;
    while (i < evenements.size() && !fini)
    {
        long long seconde = evenements[i].seconde;

        // Les secondes sans événement avant celle-ci : seulement des Tick.
        ticksSansEvenement(e, dernierTick + 1, seconde - 1);

        // Les événements de la seconde, dans l'ordre, avant le Tick.
        while (i < evenements.size() && evenements[i].seconde == seconde)
        {
            const std::string& q = evenements[i].quoi;
            ++i;
            if (q == "FIN")
            {
                finSeconde = seconde;
                fini = true;
                break; // FIN arrête tout, sans le Tick de cette seconde
            }
            if (q == "CHANGE")
            {
                ++e.total;
                e.change = true;
                e.etoile = true;
            }
            else if (q == "CTRL_S")
            {
                std::cout << seconde << " MANUEL " << e.courant << " " << e.total << "\n";
                if (e.courant == e.document)
                    e.dansDocument = e.total;
                e.etoile = false;
                e.change = false;
                e.ecoule = 0;
            }
        }
        if (fini)
            break;

        // Le Tick de cette seconde (sauf la seconde 0).
        if (seconde >= 1)
        {
            ++e.ecoule;
            if (e.change && e.ecoule >= e.intervalle)
                ecrireSecours(e, seconde);
        }
        dernierTick = seconde;
    }

    std::cout << "FIN " << finSeconde << "\n";
    std::cout << "CHEMIN_COURANT " << e.courant << "\n";
    std::cout << "ETOILE " << (e.etoile ? "OUI" : "NON") << "\n";
    std::cout << "DOCUMENT " << e.dansDocument << " SUR " << e.total << "\n";
    std::cout << "HORS_DOCUMENT " << (e.total - e.dansDocument) << "\n";
    return 0;
}

