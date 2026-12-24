// Pjesa 3: paga bruto, kontributi pensional, tatimi dhe paga neto
#include "paga.h"
using namespace std;

// Kufijtë mujorë dhe normat e tatimit në paga në Kosovë (nga gushti 2024)
const double KUFIRI_PA_TATIM = 250.0;    // deri këtu tatimi është 0%
const double KUFIRI_I_DYTE = 450.0;      // nga 250 deri 450 EUR tatimi është 8%
const double TATIMI_I_ULET = 0.08;
const double TATIMI_I_LARTE = 0.10;      // mbi 450 EUR

// Orët mbi ORET_NORMALE paguhen SHTESA_ORET herë më shumë; në fund shtohet bonusi
double llogaritBruto(const Punetori& p) {
    int oretNormale = p.oret;
    int oretShtese = 0;
    if (p.oret > ORET_NORMALE) {
        oretNormale = ORET_NORMALE;
        oretShtese = p.oret - ORET_NORMALE;
    }
    return oretNormale * p.pagaPerOre
         + oretShtese * p.pagaPerOre * SHTESA_ORET
         + p.bonusi;
}

double llogaritKontributin(double bruto) {
    return bruto * KONTRIBUTI;
}

// Tatimi llogaritet pasi të zbritet kontributi pensional.
// Çdo normë vlen vetëm për pjesën e pagës brenda kufijve të saj.
double llogaritTatimin(double bruto) {
    double baza = bruto - llogaritKontributin(bruto);

    if (baza <= KUFIRI_PA_TATIM) {
        return 0;
    }
    if (baza <= KUFIRI_I_DYTE) {
        return (baza - KUFIRI_PA_TATIM) * TATIMI_I_ULET;
    }
    return (KUFIRI_I_DYTE - KUFIRI_PA_TATIM) * TATIMI_I_ULET
         + (baza - KUFIRI_I_DYTE) * TATIMI_I_LARTE;
}

double llogaritNeto(const Punetori& p) {
    double bruto = llogaritBruto(p);
    return bruto - llogaritKontributin(bruto) - llogaritTatimin(bruto);
}
