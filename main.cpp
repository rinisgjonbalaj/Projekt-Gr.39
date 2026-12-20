// Pjesa 1: menyja dhe cikli kryesor
#include <iostream>
#include "paga.h"
using namespace std;

int main() {
    Punetori punetoret[MAX_PUNETORE];
    int numri = 0;

    // Disa punëtorë fillestarë që programi të ketë të dhëna që në fillim
    // (emri, pozita, orët, paga për orë, bonusi)
    punetoret[0] = {"Arben", "Programues", 160, 6.0, 0.0};
    punetoret[1] = {"Drita", "Dizajnere", 170, 5.5, 50.0};
    punetoret[2] = {"Besnik", "Kontabilist", 150, 4.5, 0.0};
    punetoret[3] = {"Lirije", "Menaxhere", 160, 8.0, 100.0};
    numri = 4;

    int zgjedhja = 0;

    while (zgjedhja != 9) {
        cout << "\n=== SISTEMI I PAGAVE ===" << endl;
        cout << "1) Shto punetor" << endl;
        cout << "2) Shfaq tabelen e pagave" << endl;
        cout << "3) Kerko punetor" << endl;
        cout << "4) Ndrysho te dhenat e nje punetori" << endl;
        cout << "5) Fshij punetor" << endl;
        cout << "6) Statistikat" << endl;
        cout << "7) Rendit sipas pagave neto" << endl;
        cout << "8) Punetoret me page mbi mesataren" << endl;
        cout << "9) Dil" << endl;
        cout << "Zgjedhja jote: ";

        if (!(cin >> zgjedhja)) {
            cin.clear();
            cin.ignore(1000, '\n');
            zgjedhja = 0;
        }

        cout << endl;

        if (zgjedhja == 1) {
            shtoPunetorin(punetoret, numri);
        } else if (zgjedhja == 2) {
            shfaqTabelen(punetoret, numri);
        } else if (zgjedhja == 3) {
            string emri;
            cout << "Shkruaj emrin e punetorit: ";
            cin >> emri;
            int vendi = kerkoPunetorin(punetoret, numri, emri);
            if (vendi == -1) {
                cout << "Punetori nuk u gjet." << endl;
            } else {
                shfaqPunetorin(punetoret[vendi]);
            }
        } else if (zgjedhja == 4) {
            ndryshoPunetorin(punetoret, numri);
        } else if (zgjedhja == 5) {
            fshijPunetorin(punetoret, numri);
        } else if (zgjedhja == 6) {
            shfaqStatistikat(punetoret, numri);
        } else if (zgjedhja == 7) {
            renditPunetoret(punetoret, numri);
        } else if (zgjedhja == 8) {
            shfaqMbiMesataren(punetoret, numri);
        } else if (zgjedhja == 9) {
            cout << "Mirupafshim!" << endl;
        } else {
            cout << "Zgjedhje e pavlefshme, provo perseri." << endl;
        }
    }

    return 0;
}
