// HARITA
// 01 object'i kurmayi (constructor), 02 kimin dokunabilecegini (public /
// private) acti. Bu not ikisini tek ilkede birlestirir: encapsulation
// (kapsulleme). Ornek, Visual Studio'daki Otomobil kodunun kendisidir;
// 3 dosya (Otomobil.h, Otomobil.cpp, main) burada tek .cpp'de bolumler
// halinde durur ve calisma sirasiyla anlatilir.
//   1. Encapsulation ne der, neyi korur?
//   2. Otomobil.h: class'in kunyesi (uyeler, erisim, bildirimler).
//   3. Otomobil.cpp: constructor + setter/getter govdeleri, kural nerede.
//   4. main: satir satir ne calisir, hangi sirayla.
//
// Her sey unutulursa akilda kalacak 3 cumle:
//   1. Encapsulation = veri (uyeler) private, ona erisim public fonksiyonlarla.
//      Amac gizlemek degil: uyeye yazan HER yol class'in kendi kodundan gecer.
//   2. Kural (ornegin "ModelY negatif olamaz") setter'a BIR kez yazilir;
//      constructor da bir yazma yoludur, kurali o da uygulamalidir.
//   3. Bu bir derleyici ozelligi degil, bir TASARIM ilkesidir: dil public
//      uyeye izin verir; ilkeye uymak programcinin kararidir.
//
// Onkosul: 19/03 (.h/.cpp, #pragma once, linker), 20/01 (constructor,
// initializer list), 20/02 (public/private, this, golgeleme).

#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// 1. ENCAPSULATION NE DER?
// ============================================================================
// Iki parca:
//   a) Bundling: veri ve o veri uzerinde calisan fonksiyonlar tek tipte
//      (class) durur. Otomobil'in renk'i ve setOtomobilRenk'i ayni yerde.
//   b) Erisim kisitlama: class'i kullanan kod (client: main, takim
//      arkadasin, kutuphaneni kullanan biri) uyelere DOGRUDAN dokunamaz.
//
// Neden? ModelY public olsaydi herhangi bir satir oto2.ModelY = -1;
// yazabilirdi. Derleyici bunu kabul eder; program sessizce anlamsiz bir
// deger tasir ve hata cok sonra, baska bir yerde patlar. Kaynagini bulmak
// icin ModelY'ye dokunan HER satiri aramak gerekir.
// private + setter ile ModelY'ye yazmanin tek yolu setModely'dir. Kural
// oraya yazilir; hatali deger aranacaksa bakilacak yer tek fonksiyondur.
//
// Getter/setter'in her uye icin yazilmasi zorunlu degildir: disaridan
// degismemesi gereken uyeye setter yazilmaz, okunmamasi gerekene getter.

// ============================================================================
// 2. Otomobil.h
// ============================================================================
// Header: class'in KUNYESI. Include eden her .cpp buradan object'in seklini
// (kac byte, hangi uyeler, offset'leri) ve fonksiyon imzalarini ogrenir.
// Kod CALISMAZ; derleyici sadece bilgi toplar. (#pragma once ve neden
// <iostream> yok: 19/03 NOT.md.)

class Otomobil
{
public:
    // Uye fonksiyonlar: class'in { } icinde bildirildikleri icin UYEDIRLER;
    // gizli this parametresi ve private'a erisim buradan gelir (20/02 bol.1).
    // public olmalari sadece main'in onlari cagirabilmesi icindir.

    Otomobil(std::string _renk, std::string _model, int _beygir, int _my);

    void ruhsatBelgesiGoster() const;   // const: object'i DEGISTIRMEZ sozu

    void setOtomobilRenk(std::string _renk);
    std::string getOtomobilRenk() const;

    void setOtomobilModel(std::string _model);
    std::string getOtomobilModel() const;

    void setOtomobilBeygir(int _beygir);
    int getOtomobilBeygir() const;

    void setModely(int _my);
    int getmodelY() const;

    // Bildirimdeki parametre adlari (_renk, _my...) derleyici icin
    // onemsizdir, yazilmayabilir de: void setModely(int);

private:
    // Veri: hepsi private. Bellekte bu sirayla durur ve constructor'da
    // BU SIRAYLA kurulur (initializer list'teki yazilis sirasi degil).
    std::string renk;
    std::string model;
    int beygirGucu = 0;   // default member initializer: cop deger tasimaz
    int ModelY = 0;
};

// Getter'lardaki const: Visual Studio'daki kodda getter'lar const degil.
// Simdilik sorun cikmaz cunku getter'lar const object uzerinden
// cagrilmiyor. Ama for (const Otomobil& o : garaj) icinde
// o.getOtomobilRenk() yazarsan MSVC C2662 verir: const object uzerinden
// sadece const uye fonksiyon cagrilabilir. Kural: object'i degistirmeyen
// her uye fonksiyon const olsun.

// ============================================================================
// 3. Otomobil.cpp
// ============================================================================
// Govdeler. Otomobil:: her govdeyi class'taki bildirimine baglar; yazilmasa
// govde bagimsiz fonksiyon sanilir (C2065, sonra LNK2019; 20/02 bol.1).

// --- Constructor -----------------------------------------------------------
// Sira (20/01 bol.1 ve 4):
//   1) main'de oto1 icin yer zaten ayrilmis; this = &oto1.
//   2) Argumanlar parametrelere kopyalanir ("Mavi" -> std::string _renk).
//   3) { acilmadan once uyeler BILDIRIM sirasiyla kurulur:
//        renk(_renk), model(_model), beygirGucu(0 ile), ModelY(0 ile).
//      beygirGucu ve ModelY'yi listeye yazmadik: kurallari setter'da
//      oldugu icin govdede setter'dan geciriyoruz (asagida).
//   4) Govde calisir.
//   5) } kapaninca parametreler yok olur, oto1'in omru baslar.
//
// Visual Studio'daki surum:
//   : renk(_renk), model(_model), ModelY(_my), beygirGucu(_beygir) {}
// Bu da dogru calisir; ama listede ModelY once yazilsa da beygirGucu once
// kurulur. Listeyi bildirim sirasiyla yazmak aliskanlik olmali.
// O surum HATALI DEGIL: setter'larda henuz kural yok, korunacak bir sey de
// yok. Acik, setter'a kural EKLENDIGI anda dogar. ModelY'ye yazan iki yol
// vardir:
//   1) oto.setModely(-1);                      -> kuraldan gecer, reddedilir
//   2) Otomobil oto("Mavi","BMW",200,-1);      -> listedeki ModelY(_my)
//      setter'i HIC cagirmadan yazar; object -1 ile dogar.
// Kural sadece setter'da olursa 2. yol onu atlar. Cozum: constructor da
// degeri setter'dan gecirir; kural tek yerde kalir, iki yol da ondan gecer.
// Genel ilke: bir uyeye yazan HER yol (constructor dahil) kuraldan gecmeli.

Otomobil::Otomobil(std::string _renk, std::string _model, int _beygir, int _my)
    : renk(_renk), model(_model)
{
    setOtomobilBeygir(_beygir);   // kural constructor'da da gecerli
    setModely(_my);
}

// --- Setter'lar: kural burada ------------------------------------------------
// Parametre adi uyeden farkli (_renk) oldugu icin golgeleme yok.
// Ayni ad olsaydi: renk = renk; uyeyi DEGISTIRMEZ, this->renk = renk;
// gerekir (20/02 bol.5). Her fonksiyonun parametresi sadece kendi
// govdesinde yasar; burada _renk adini secmek baska fonksiyonu etkilemez.

void Otomobil::setOtomobilRenk(std::string _renk)
{
    renk = _renk;                 // renk = this->renk
}

void Otomobil::setOtomobilModel(std::string _model)
{
    model = _model;
}

void Otomobil::setOtomobilBeygir(int _beygir)
{
    if (_beygir < 0) {
        std::cout << "  reddedildi: beygir " << _beygir << "\n";
        return;                   // eski deger korunur
    }
    beygirGucu = _beygir;
}

void Otomobil::setModely(int _my)
{
    if (_my < 1886) {             // ilk otomobil 1886: daha eskisi anlamsiz
        std::cout << "  reddedildi: model yili " << _my << "\n";
        return;
    }
    ModelY = _my;
}

// --- Getter'lar ----------------------------------------------------------------
// Parametre yok; return renk; icin en yakin renk uyedir (this->renk).
// Deger KOPYA olarak doner: cagiran onu degistirse bile uye degismez.

std::string Otomobil::getOtomobilRenk() const  { return renk; }
std::string Otomobil::getOtomobilModel() const { return model; }
int Otomobil::getOtomobilBeygir() const        { return beygirGucu; }
int Otomobil::getmodelY() const                { return ModelY; }

void Otomobil::ruhsatBelgesiGoster() const
{
    // const fonksiyonda this'in tipi const Otomobil*: uyeleri okuyabilir,
    // yazamaz (model = "x"; burada C3490).
    std::cout << "Model       : " << model << "\n";
    std::cout << "Renk        : " << renk << "\n";
    std::cout << "Beygir Gucu : " << beygirGucu << "\n";
    std::cout << "Model Yili  : " << ModelY << "\n\n";
}

// ============================================================================
// 4. main: CALISMA SIRASI
// ============================================================================
// Gercek projede main ayri .cpp'dedir ve govdeleri GORMEZ, sadece
// header'daki bildirimleri gorur; cagrilari linker baglar (19/03).

int main()
{
    // (1) Yer ayrilir, constructor calisir: renk/model listeden, beygir ve
    //     yil setter'lardan gecer.
    Otomobil oto1("Mavi", "BMW", 200, 2011);

    // (2) renk private: oto1.renk = "beyaz"; -> C2248. Tek yol setter.
    //     Derleyicinin gordugu: Otomobil::setOtomobilRenk(&oto1, "beyaz")
    oto1.setOtomobilRenk("beyaz");

    Otomobil oto2("Gri", "Audi", 600, 2005);
    oto2.setModely(2016);         // 2005 -> 2016
    oto2.setModely(-1);           // reddedilir, 2016 kalir

    // (3) Kural dogarken de calisir: -5 reddedilir, beygirGucu 0 kalir.
    Otomobil oto3("Bordo", "Clio", -5, 2025);

    // (4) Okumak da getter'dan: oto2.ModelY -> C2248.
    std::cout << "oto2 model yili: " << oto2.getmodelY() << "\n\n";

    // (5) vector, uc object'in KOPYALARINI tutar; garaj[0] ile oto1 artik
    //     ayri object'lerdir. o: her elemana baglanan const referans (kopya
    //     yok); const oldugu icin sadece const uye fonksiyon cagrilabilir.
    std::vector<Otomobil> garaj{ oto1, oto2, oto3 };
    for (const Otomobil& o : garaj)
        o.ruhsatBelgesiGoster();

    return 0;
    // (6) Yok edilme kurulmanin tersi sirasiyla: once garaj (icindeki
    //     kopyalar), sonra oto3, oto2, oto1.
}

// CIKTI:
//   reddedildi: model yili -1
//   reddedildi: beygir -5
// oto2 model yili: 2016
//
// Model       : BMW
// Renk        : beyaz
// Beygir Gucu : 200
// Model Yili  : 2011
//
// Model       : Audi
// Renk        : Gri
// Beygir Gucu : 600
// Model Yili  : 2016
//
// Model       : Clio
// Renk        : Bordo
// Beygir Gucu : 0
// Model Yili  : 2025
