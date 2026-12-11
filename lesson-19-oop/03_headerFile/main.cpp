#include "Otomobil.h"   // kendi dosyan: tirnak
#include <vector>       // standart kutuphane: kose parantez

int main()
{
    Otomobil oto1, oto2, oto3;

    oto1.renk = "Mavi";
    oto1.beygirGucu = 280;
    oto1.model = "BMW";

    oto2.renk = "Gri";
    oto2.beygirGucu = 600;
    oto2.model = "AUDI";

    oto3.renk = "Bordo";
    oto3.beygirGucu = 110;
    oto3.model = "CLIO";

    // main, ruhsatBelgesiGoster'in GOVDESINI hic gormedi; sadece header'daki
    // bildirimi gordu. Govdeyi linker baglayacak (NOT.md bolum 3).
    std::vector<Otomobil> garaj{oto1, oto2, oto3};   // 02 bolum 5
    for (const Otomobil& o : garaj)
        o.ruhsatBelgesiGoster();

    return 0;
}
