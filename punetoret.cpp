// Pjesa 2: shtimi, kërkimi, ndryshimi dhe fshirja e punëtorëve
#include <iostream>
#include "paga.h"
using namespace std;

void shtoPunetorin(Punetori punetoret[], int& numri) {
    if (numri >= MAX_PUNETORE) {
        cout << "Lista eshte plot!" << endl;
        return;
    }

    Punetori p;
    cout << "Emri (pa hapesira): ";
    cin >> p.emri;

    // Nuk lejojmë dy punëtorë me të njëjtin emër
    if (kerkoPunetorin(punetoret, numri, p.emri) != -1) {
        cout << "Ekziston tashme nje punetor me kete emer!" << endl;
        return;
    }

    cout << "Pozita (pa hapesira): ";
    cin >> p.pozita;

    // Përsërit pyetjen derisa të futet numër i vlefshëm
    cout << "Oret e punuara ne muaj: ";
    while (!(cin >> p.oret) || p.oret < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vlere e pavlefshme. Provo perseri: ";
    }

    cout << "Paga per ore (EUR): ";
    while (!(cin >> p.pagaPerOre) || p.pagaPerOre <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vlere e pavlefshme. Provo perseri: ";
    }

    cout << "Bonusi mujor (EUR, shkruaj 0 nese nuk ka): ";
    while (!(cin >> p.bonusi) || p.bonusi < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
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
    cin >> emri;

    int vendi = kerkoPunetorin(punetoret, numri, emri);
    if (vendi == -1) {
        cout << "Punetori nuk u gjet." << endl;
        return;
    }

    cout << "Cfare deshiron te ndryshosh?" << endl;
    cout << "1) Pozita  2) Oret  3) Paga per ore  4) Bonusi" << endl;
    cout << "Zgjedhja: ";
    int zgjedhja;
    cin >> zgjedhja;

    if (zgjedhja == 1) {
        cout << "Pozita e re: ";
        cin >> punetoret[vendi].pozita;
    } else if (zgjedhja == 2) {
        cout << "Oret e reja: ";
        while (!(cin >> punetoret[vendi].oret) || punetoret[vendi].oret < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Vlere e pavlefshme. Provo perseri: ";
        }
    } else if (zgjedhja == 3) {
        cout << "Paga e re per ore: ";
        while (!(cin >> punetoret[vendi].pagaPerOre) || punetoret[vendi].pagaPerOre <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Vlere e pavlefshme. Provo perseri: ";
        }
    } else if (zgjedhja == 4) {
        cout << "Bonusi i ri: ";
        while (!(cin >> punetoret[vendi].bonusi) || punetoret[vendi].bonusi < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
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
    cin >> emri;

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
