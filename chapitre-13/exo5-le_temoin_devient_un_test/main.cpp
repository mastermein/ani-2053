#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef vector<vector<long long>> Image;

static Image lireImage(int w, int h)
{
    Image image(h, vector<long long>(w, 0));
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            cin >> image[y][x];
        }
    }
    return image;
}

int main()
{
    string mot;
    int w = 0;
    int h = 0;
    cin >> mot >> w >> h;
    Image texture = lireImage(w, h);

    int k = 0;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    for (int i = 0; i < k; i++)
    {
        string nom, flip;
        cin >> nom >> flip;

        Image obtenue = lireImage(w, h);

        bool flipX = (flip.find('X') != string::npos);
        bool flipY = (flip.find('Y') != string::npos);

        Image attendue(h, vector<long long>(w, 0));
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++)
            {
                int xs = flipX ? (w - 1 - x) : x;
                int ys = flipY ? (h - 1 - y) : y;
                attendue[y][x] = texture[ys][xs];
            }
        }

        bool trouve = false;
        int px = 0;
        int py = 0;
        for (int y = 0; y < h && !trouve; y++)
        {
            for (int x = 0; x < w && !trouve; x++)
            {
                if (attendue[y][x] != texture[y][x])
                {
                    trouve = true;
                    px = x;
                    py = y;
                }
            }
        }

        if (!trouve)
        {
            cout << nom << " AVEUGLE\n";
            aveugles++;
            continue;
        }

        int differents = 0;
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++)
            {
                if (obtenue[y][x] != attendue[y][x])
                {
                    differents++;
                }
            }
        }

        cout << nom << " PIXEL " << px << " " << py
             << " ATTENDU " << attendue[py][px];
        if (differents == 0)
        {
            cout << " OK\n";
        }
        else
        {
            cout << " ECHEC " << differents << "\n";
            echecs++;
        }
    }

    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";

    return 0;
}

