#include <iostream>
#include <string>

using namespace std;

int main()
{
    string mot;
    long long w = 0;
    long long h = 0;
    cin >> mot >> w >> h;

    long long cx = 0;
    long long cy = 0;
    long long z = 1;
    cin >> mot >> cx >> cy >> mot >> z;

    int n = 0;
    cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; i++)
    {
        string nom, genre;
        long long x = 0;
        long long y = 0;
        cin >> nom >> genre >> x >> y;

        long long pxMonde = (x - cx) * z + w / 2;
        long long pyMonde = (y - cy) * z + h / 2;

        long long donneX = x;
        long long donneY = y;
        long long vouluX = pxMonde;
        long long vouluY = pyMonde;

        if (genre == "MAIN")
        {
            donneX = pxMonde;
            donneY = pyMonde;
        }
        else if (genre == "ECRAN")
        {
            vouluX = x;
            vouluY = y;
        }

        long long avantX = donneX;
        long long avantY = donneY;

        long long apresX = (donneX - cx) * z + w / 2;
        long long apresY = (donneY - cy) * z + h / 2;

        bool justeAvant = (avantX == vouluX && avantY == vouluY);
        bool justeApres = (apresX == vouluX && apresY == vouluY);

        string statut;
        if (justeAvant && justeApres)
        {
            statut = "INTACT";
            intacts++;
        }
        else if (!justeAvant && justeApres)
        {
            statut = "REPARE";
            repares++;
        }
        else
        {
            statut = "CASSE";
            casses++;
        }

        cout << nom << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << "\n";
    }

    cout << "REPARES " << repares << "\n";
    cout << "CASSES " << casses << "\n";
    cout << "INTACTS " << intacts << "\n";

    return 0;
}
