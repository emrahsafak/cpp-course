#include "Otomobil.h"
#include <iostream>   // cout burada kullaniliyor, include da burada

// Otomobil:: -> "bu fonksiyon Otomobil class'ina ait" (scope resolution).
// Bu yazilmasaydi derleyici bunu bagimsiz bir fonksiyon sanardi.
void Otomobil::ruhsatBelgesiGoster() const
{
    // model = this->model (01 bolum 5). Otomobil::model yazmak da calisir
    // ama gereksizdir: zaten Otomobil'in icindeyiz.
    std::cout << "Model       : " << model << "\n";
    std::cout << "Renk        : " << renk << "\n";
    std::cout << "Beygir Gucu : " << beygirGucu << "\n\n";
}
