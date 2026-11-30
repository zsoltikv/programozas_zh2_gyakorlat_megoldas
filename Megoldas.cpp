#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

struct Merkozes {
    int hazaiGol, vendegGol;
    string hazai, vendeg;
    int hazaiFelido, vendegFelido;
    int sarga, piros;
};

void beolvas(vector<Merkozes>& v) {
    ifstream f("merkozes.txt");
    Merkozes m;

    while (f >> m.hazaiGol >> m.vendegGol
        >> m.hazai >> m.vendeg
        >> m.hazaiFelido >> m.vendegFelido) {

        m.sarga = rand() % 7 + 2;

        do {
            cout << m.hazai << " - " << m.vendeg
                << " piroslapok szama (0-3): ";

            if (!(cin >> m.piros)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                m.piros = -1;
            }

        } while (m.piros < 0 || m.piros > 3);

        v.push_back(m);
    }

    f.close();
}

void kiir(const Merkozes& m) {
    cout << m.hazai << " - " << m.vendeg
        << " " << m.hazaiGol << ":" << m.vendegGol
        << " (" << m.hazaiFelido << ":"
        << m.vendegFelido << ")"
        << " sargalap: " << m.sarga
        << " piroslap: " << m.piros << endl;
}

void lista(const vector<Merkozes>& v) {
    cout << "Osszesen " << v.size()
        << " merkozes" << endl;

    for (int i = 0; i < v.size(); i++) {
        kiir(v[i]);
    }
}

double golatlag(const vector<Merkozes>& v) {
    int osszeg = 0;

    for (int i = 0; i < v.size(); i++) {
        osszeg += v[i].hazaiGol + v[i].vendegGol;
    }

    return (double)osszeg / v.size();
}

void legtobbGol(const vector<Merkozes>& v) {
    int maxi = 0;

    for (int i = 1; i < v.size(); i++) {
        if (v[i].hazaiGol + v[i].vendegGol >
            v[maxi].hazaiGol + v[maxi].vendegGol) {
            maxi = i;
        }
    }

    kiir(v[maxi]);
}

void forditas(const vector<Merkozes>& v) {
    bool volt = false;

    for (int i = 0; i < v.size(); i++) {

        if ((v[i].hazaiFelido < v[i].vendegFelido &&
            v[i].hazaiGol > v[i].vendegGol) ||

            (v[i].hazaiFelido > v[i].vendegFelido &&
                v[i].hazaiGol < v[i].vendegGol)) {

            kiir(v[i]);
            volt = true;
        }
    }

    if (!volt) {
        cout << "Nem volt olyan csapat, amely "
            << "forditani tudott!" << endl;
    }
}

void gyozelmek(const vector<Merkozes>& v) {
    int hazai = 0, vendeg = 0;

    for (int i = 0; i < v.size(); i++) {
        if (v[i].hazaiGol > v[i].vendegGol)
            hazai++;
        else if (v[i].hazaiGol < v[i].vendegGol)
            vendeg++;
    }

    cout << "Hazai gy: " << hazai
        << " Vendeg gy: " << vendeg << endl;

    if (hazai > vendeg)
        cout << "Hazai gyozelembol volt tobb.";
    else if (vendeg > hazai)
        cout << "Vendeg gyozelembol volt tobb.";
    else
        cout << "Egyenlo szamu gyozelem volt.";

    cout << endl;
}

void kivalogatas(const vector<Merkozes>& v) {
    vector<Merkozes> tobb2;

    for (int i = 0; i < v.size(); i++) {
        if (v[i].hazaiGol + v[i].vendegGol > 2) {
            tobb2.push_back(v[i]);
        }
    }

    ofstream f("tobb2.txt");

    for (int i = 0; i < tobb2.size(); i++) {
        Merkozes m = tobb2[i];

        string sor = m.hazai + " - " + m.vendeg
            + " " + to_string(m.hazaiGol)
            + ":" + to_string(m.vendegGol)
            + " (" + to_string(m.hazaiFelido)
            + ":" + to_string(m.vendegFelido)
            + ") "
            + to_string(m.hazaiGol + m.vendegGol)
            + " gol";

        cout << sor << endl;
        f << sor << endl;
    }

    f.close();
}

void ellenorzes(const vector<Merkozes>& v) {
    int mingol = v[0].hazaiGol + v[0].vendegGol;
    int maxsarga = v[0].sarga;
    int mini = 0, maxi = 0;

    for (int i = 1; i < v.size(); i++) {
        if (v[i].hazaiGol + v[i].vendegGol < mingol) {
            mingol = v[i].hazaiGol + v[i].vendegGol;
            mini = i;
        }

        if (v[i].sarga > maxsarga) {
            maxsarga = v[i].sarga;
            maxi = i;
        }
    }

    bool igaz = false;

    for (int i = 0; i < v.size(); i++) {
        if (v[i].hazaiGol + v[i].vendegGol == mingol
            && v[i].sarga == maxsarga) {
            igaz = true;
            break;
        }
    }

    if (igaz) {
        cout << "Igaz!" << endl;
    }
    else {
        cout << "Nem igaz, mert:" << endl;

        cout << "Legkevesebb gol: ";
        kiir(v[mini]);

        cout << "Legtobb sargalap: ";
        kiir(v[maxi]);
    }
}

int main() {
    srand(time(NULL));

    vector<Merkozes> v;

    cout << "2. feladat" << endl;
    beolvas(v);

    if (v.empty()) {
        cout << "Nincs beolvashato adat!" << endl;
        return 1;
    }

    cout << "\n3. feladat" << endl;
    lista(v);

    cout << "\n4. feladat" << endl;
    cout << "Golatlag: " << golatlag(v) << endl;

    cout << "\n5. feladat" << endl;
    legtobbGol(v);

    cout << "\n6. feladat" << endl;
    forditas(v);

    cout << "\n7. feladat" << endl;
    gyozelmek(v);

    cout << "\n8. feladat" << endl;
    kivalogatas(v);

    cout << "\n9. feladat" << endl;
    ellenorzes(v);

    return 0;
}