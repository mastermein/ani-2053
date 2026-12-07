#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main()
{
    
    vector<string> declares;                 
    set<string> dejaDeclares;                
    map<string, string> premiereEcriture;   
    set<string> lus;                         
    vector<pair<string, string>> getters;    
    set<string> appeles;                     
    int ignores = 0;                         

    string ligne;
    while (getline(cin, ligne))
    {
        istringstream flux(ligne);
        string lieu, genre;

        if (!(flux >> lieu >> genre))
        {
            continue;
        }

        if (genre == "COMMENTE")
        {
            ignores++;
        }
        else if (genre == "DECL")
        {
            string m;
            flux >> m;
            if (dejaDeclares.insert(m).second)
            {
                declares.push_back(m);
            }
        }
        else if (genre == "ECRIT")
        {
            string m;
            flux >> m;
            premiereEcriture.emplace(m, lieu);
        }
        else if (genre == "LU")
        {
            string m;
            flux >> m;
            lus.insert(m);
        }
        else if (genre == "GETTER")
        {
            string g, m;
            flux >> g >> m;
            getters.push_back(make_pair(g, m));
        }
        else if (genre == "APPEL")
        {
            string g;
            flux >> g;
            appeles.insert(g);
        }
    }

    int morts = 0;
    for (const string& m : declares)
    {
        map<string, string>::const_iterator ecriture = premiereEcriture.find(m);

        if (ecriture == premiereEcriture.end())
        {
            cout << m << " JAMAIS_ECRIT\n";
            continue;
        }

        bool vivant = (lus.count(m) > 0);
        for (const pair<string, string>& g : getters)
        {
            if (g.second == m && appeles.count(g.first) > 0)
            {
                vivant = true;
            }
        }

        if (vivant)
        {
            cout << m << " VIVANT\n";
        }
        else
        {
            cout << m << " MORT " << ecriture->second << "\n";
            morts++;
        }
    }

    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}
