#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;
// Aufgabe 1: CZufall Klasse
class CZufall
{
public:
    void initialisiere(int s)
    {
        srand(s);
    }

    int wert(int a, int b)
    {
        if (a > b)
        {
            swap(a, b);
        }
        return a + (rand() % (b - a + 1));
    }

    void test(int a, int b, int N)
    {
        vector<int> counts(b - a + 1, 0);

        for (int i = 0; i < N; ++i)
        {
            int num = wert(a, b);
            counts[num - a]++;
        }

        std::cout << "Haeufigkeiten (" << a << "-" << b << "), N=" << N << ":\n";
        for (size_t i = 0; i < counts.size(); ++i)
        {
            cout << (a + i) << ": " << counts[i] << " (" << (100.0 * counts[i] / N) << "%)\n";
        }
    }

    void test_falsch(int a, int b, int N)
    {
        vector<int> counts(b - a + 1, 0);

        for (int i = 0; i < N; ++i)
        {
            initialisiere(time(NULL));
            int num = wert(a, b);
            counts[num - a]++;
        }

        cout << "Haeufigkeiten mit falscher Initialisierung ("
             << a << "-" << b << "), N=" << N << ":\n";
        for (size_t i = 0; i < counts.size(); ++i)
        {
            cout << (a + i) << ": " << counts[i] << " (" << (100.0 * counts[i] / N) << "%)\n";
        }
    }
};

// Aufgabe 2: Lotto Implementierung
class CLotto
{
private:
    int k;
    int n;
    vector<int> tippzettel;
    CZufall random;

public:
    CLotto(int k, int n, int s) : k(k), n(n)
    {
        if (s < 0)
            random.initialisiere(time(NULL));
        else
            random.initialisiere(s);
    }

    void eingabeTippzettel(const vector<int> &tipp)
    {
        tippzettel = tipp;
    }

    vector<int> ziehungdurchfuerung()
    {
        vector<int> allNum(n);
        // Fülle Vektor mit allen möglichen Zahlen (1 bis n)
        for (int i = 0; i < n; i++)
        {
            allNum[i] = i + 1;
        }

        // Mische den Vektor
        int i = 0;
        while (i < k)
        {
            int zufallsIndex = random.wert(i, n - 1);
            swap(allNum[i], allNum[zufallsIndex]);
            i++;
        }

        // Nimm die ersten k Elemente als Ziehung
        return vector<int>(allNum.begin(), allNum.begin() + k);
    }

    int vergleiche(const vector<int> &gezogeneZahlen)
    {
        int count = 0;
        for (int tippZahl : tippzettel)
        {
            bool gefunden = false;
            for (int gezogeneZahl : gezogeneZahlen)
            {
                if (tippZahl == gezogeneZahl)
                {
                    gefunden = true;
                    break;
                }
            }
            if (gefunden)
            {
                count++;
            }
        }
        return count;
    }

    double monteCarlo(int r, int N, int typ)
    {
        int erfolgreichVersuche = 0;

        if (typ == 1)
        {
            // Spieler 1: fester Tippzettel
            for (int i = 0; i < N; ++i)
            {
                vector<int> zieh = ziehungdurchfuerung();
                if (vergleiche(zieh) == r)
                    erfolgreichVersuche++;
            }
        }
        else
        {
            // Spieler 2: zufälliger Tippzettel jedes Mal
            for (int i = 0; i < N; ++i)
            {
                eingabeTippzettel(ziehungdurchfuerung()); // Neuer Tippzettel
                if (vergleiche(ziehungdurchfuerung()) == r)
                    erfolgreichVersuche++;
            }
        }

        return static_cast<double>(erfolgreichVersuche) / N;
    }
};

// Hauptprogramm
int main()
{
    std::cout << "Aufgabe 1: CZufall Tests \n\n";

    CZufall random;

    // Test a) Gleicher Seed
    cout << "Test a) Gleicher S:\n";
    cout << "Erster Durchgang:\n";
    random.initialisiere(31);
    random.test(3, 7, 10000);
    cout << "Zweiter Durchgang: \n";
    random.initialisiere(31);
    random.test(3, 7, 10000);

    // Test b) Unterschiedliche Seeds
    cout << "\nTest b) Unterschiedliche S:\n";
    cout << "Erster Durchgang:\n";
    random.initialisiere(150);
    random.test(3, 7, 10000);
    cout << "Zweiter Durchgang: \n";
    random.initialisiere(578);
    random.test(3, 7, 10000);

    // Test c) time(NULL) Seed
    cout << "\nTest c) time(NULL) S:\n";
    cout << "Erster Durchgang:\n";
    random.initialisiere(time(NULL));
    random.test(3, 7, 10000);
    cout << "Zweiter Durchgang: \n";
    random.initialisiere(time(NULL));
    random.test(3, 7, 10000);

    // Test d) test_falsch
    cout << "\nTest d) test_falsch:\n";
    random.test_falsch(3, 7, 10000);

    cout << "\n Aufgabe 2: Lotto Simulation \n\n";

    int r = 3;       // Anzahl Richtige, die betrachtet werden
    int k = 5;       // 6 aus ...
    int n = 28;      // ... 49
    int N = 1000000; // Anzahl Simulationen

    CLotto lotto1(k, n, -1); // für Spieler 1
    CLotto lotto2(k, n, -1); // für Spieler 2

    vector<int> festerTipp = {1, 2, 3, 4, 5, 6};
    lotto1.eingabeTippzettel(festerTipp);

    double p1 = lotto1.monteCarlo(r, N, 1);
    cout << "Spieler 1 (fester Tippzettel): P(" << r << " Richtige) = "
         << p1 << endl;

    double p2 = lotto2.monteCarlo(r, N, 2);
    cout << "Spieler 2 (zufaelliger Tippzettel): P(" << r << " Richtige) = "
         << p2 << endl;
    system("Pause");

    return 0;
}