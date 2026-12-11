#pragma once
#include <string>   // sadece string lazim; iostream burada gereksiz

// Header: class'in KUNYESI. Diger .cpp dosyalari bunu include edip
// "Otomobil kac byte, hangi alanlar, hangi fonksiyonlar var" bilgisini alir.
class Otomobil
{
public:
    std::string renk;
    std::string model;
    int beygirGucu = 0;   // 02 bolum 1: int kendini baslatmaz

    void ruhsatBelgesiGoster() const;   // sadece BILDIRIM: govde yok
};
