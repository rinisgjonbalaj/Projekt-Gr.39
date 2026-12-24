// Pjesa 2: shtimi, kërkimi, ndryshimi dhe fshirja e punëtorëve
#include <cstdlib>
#include <iostream>
#include <sstream>
#include "paga.h"
using namespace std;

// Lexon një rresht të tërë dhe heq hapësirat në fillim e në fund
string lexoRresht() {
    string rreshti;
    if (!getline(cin, rreshti)) {
        // Inputi u mbyll (p.sh. Ctrl+Z); pa këtë programi do të pyeste pa fund
        cout << endl << "Inputi u mbyll." << endl;
        exit(0);
    }
    size_t fillimi = rreshti.find_first_not_of(" \t\r");
    if (fillimi == string::npos) {
        return "";
    }
    size_t fundi = rreshti.find_last_not_of(" \t\r");
    return rreshti.substr(fillimi, fundi - fillimi + 1);
}

// Përsërit pyetjen derisa të shkruhet diçka
string lexoTekst() {
    string teksti = lexoRresht();
    while (teksti == "") {
        cout << "Nuk mund te jete bosh. Provo perseri: ";
        teksti = lexoRresht();
    }
    return teksti;
}

// Kthen true vetëm nëse i gjithë rreshti është numër i plotë ("160.5" nuk pranohet)
bool lexoNumerTePlote(int& numri) {
    istringstream rreshti(lexoRresht());
    char teprica;
    return (rreshti >> numri) && !(rreshti >> teprica);
}

// Njësoj, por pranon edhe numra me pikë dhjetore
bool lexoNumer(double& numri) {
    istringstream rreshti(lexoRresht());
    char teprica;
    return (rreshti >> numri) && !(rreshti >> teprica);
}

void shtoPunetorin(Punetori punetoret[], int& numri) {
    if (numri >= MAX_PUNETORE) {
        cout << "Lista eshte plot!" << endl;
        return;
    }

    Punetori p;
    cout << "Emri: ";
    p.emri = lexoTekst();

    // Nuk lejojmë dy punëtorë me të njëjtin emër
    if (kerkoPunetorin(punetoret, numri, p.emri) != -1) {
        cout << "Ekziston tashme nje punetor me kete emer!" << endl;
        return;
    }

    cout << "Pozita: ";
    p.pozita = lexoTekst();

    // Përsërit pyetjen derisa të futet numër i vlefshëm
    cout << "Oret e punuara ne muaj (numer i plote): ";
    while (!lexoNumerTePlote(p.oret) || p.oret < 0) {
        cout << "Vlere e pavlefshme. Provo perseri: ";
    }

    cout << "Paga per ore (EUR): ";
    while (!lexoNumer(p.pagaPerOre) || p.pagaPerOre <= 0) {
        cout << "Vlere e pavlefshme. Provo perseri: ";
    }

    cout << "Bonusi mujor (EUR, shkruaj 0 nese nuk ka): ";
    while (!lexoNumer(p.bonusi) || p.bonusi < 0) {
        cout << "Vlere e pavlefshme. Provo perseri: ";
    }

    punetoret[numri] = p;
    numri++;
    cout << "Punetori " << p.emri << " u shtua me sukses." << endl;
}

// Kthen vendin në varg ose -1 nëse nuk gjendet
int kerkoPunetorin(const Punetori punetoret[], int numri, string emri) {
    for (int i = 0; i < numri; i++) {
        if (punetoret[i].emri == emri) {
            return i;
        }
    }
    return -1;
}

// Ndryshon një të dhënë të një punëtori ekzistues
void ndryshoPunetorin(Punetori punetoret[], int numri) {
    string emri;
    cout << "Emri i punetorit qe do te ndryshohet: ";
    emri = lexoTekst();

    int vendi = kerkoPunetorin(punetoret, numri, emri);
    if (vendi == -1) {
        cout << "Punetori nuk u gjet." << endl;
        return;
    }

    cout << "Cfare deshiron te ndryshosh?" << endl;
    cout << "1) Pozita  2) Oret  3) Paga per ore  4) Bonusi" << endl;
    cout << "Zgjedhja: ";
    int zgjedhja;
    if (!lexoNumerTePlote(zgjedhja)) {
        zgjedhja = 0;
    }

    if (zgjedhja == 1) {
        cout << "Pozita e re: ";
        punetoret[vendi].pozita = lexoTekst();
    } else if (zgjedhja == 2) {
        cout << "Oret e reja (numer i plote): ";
        while (!lexoNumerTePlote(punetoret[vendi].oret) || punetoret[vendi].oret < 0) {
            cout << "Vlere e pavlefshme. Provo perseri: ";
        }
    } else if (zgjedhja == 3) {
        cout << "Paga e re per ore: ";
        while (!lexoNumer(punetoret[vendi].pagaPerOre) || punetoret[vendi].pagaPerOre <= 0) {
            cout << "Vlere e pavlefshme. Provo perseri: ";
        }
    } else if (zgjedhja == 4) {
        cout << "Bonusi i ri: ";
        while (!lexoNumer(punetoret[vendi].bonusi) || punetoret[vendi].bonusi < 0) {
            cout << "Vlere e pavlefshme. Provo perseri: ";
        }
    } else {
        cout << "Zgjedhje e pavlefshme." << endl;
        return;
    }
    cout << "Te dhenat u ndryshuan." << endl;
}

void fshijPunetorin(Punetori punetoret[], int& numri) {
    string emri;
    cout << "Emri i punetorit qe do te fshihet: ";
    emri = lexoTekst();

    int vendi = kerkoPunetorin(punetoret, numri, emri);
    if (vendi == -1) {
        cout << "Punetori nuk u gjet." << endl;
        return;
    }

    // Zhvendos të gjithë punëtorët pas tij një vend para
    for (int i = vendi; i < numri - 1; i++) {
        punetoret[i] = punetoret[i + 1];
    }
    numri--;
    cout << "Punetori " << emri << " u fshi." << endl;
}

void shfaqPunetorin(const Punetori& p) {
    cout << "Emri: " << p.emri << endl;
    cout << "Pozita: " << p.pozita << endl;
    cout << "Oret e punuara: " << p.oret << endl;
    cout << "Paga per ore: " << p.pagaPerOre << " EUR" << endl;
    cout << "Bonusi: " << p.bonusi << " EUR" << endl;
    cout << "Paga bruto: " << llogaritBruto(p) << " EUR" << endl;
    cout << "Paga neto: " << llogaritNeto(p) << " EUR" << endl;
}
