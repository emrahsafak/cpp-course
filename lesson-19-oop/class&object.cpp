// HARITA
// 01'de class/object farkini ve bellekteki karsiligini kurduk. Bu not bir
// object'in hayatina bakiyor: olustugu anda icinde ne var, kopyalaninca ne
// olur, ona pointer ile ve fonksiyonla nasil erisilir, cok sayida object
// nasil tutulur.
//
// Her sey unutulursa akilda kalacak 3 cumle:
//   1. Object olustugu anda alanlarin degeri TIPLERINE baglidir: string bos
//      baslar, int ise COP deger tasir. Bu fark constructor'in var olma
//      sebebidir.
//   2. oto2 = oto1; iki object'i baglamaz; oto1'in her alanini oto2'ye
//      kopyalar. Sonra ikisi tamamen bagimsizdir.
//   3. Object'e pointer veya referansla erismek, 15. bolumdeki struct
//      pointer'inin aynisidir; object'i kopyalamadan uzerinde calismanin yolu.

#include <iostream>
#include <string>
#include <vector>
#include <cstddef>

// ============================================================================
// 1. "Otomobil oto1;" SATIRINDA NE OLUYOR? ALANLAR HANGI DEGERLE BASLAR?
// ============================================================================
// 01'deki Otomobil'den bir object olustur ve renk'e deger vermeden
// yazdir: bos string.
// Simdi class'a int km; ekle ve km'yi deger vermeden yazdir: COP deger.
// Ayni satir, iki alan, iki farkli davranis. Neden?
//
// Object olustugunda her alan KENDI TIPININ kuralina gore baslatilir:
//   - std::string bir class'tir ve kendi "baslangic kodu" vardir
//     (constructor). Bu kod calisir, string'i bos ("") yapar.
//   - int temel bir tiptir (fundamental type); baslangic kodu yoktur.
//     Bellekte o adreste ne kaldiysa o durur: onceki fonksiyonlardan
//     kalmis rastgele byte'lar. Buna "uninitialized" (baslatilmamis) denir.
//
//   Otomobil oto1;  sonrasi:
//   +-----------------+-------------------------------+
//   | oto1.renk       | ""   (string kendini bosaltti) |
//   | oto1.km         | ???  (eski byte'lar, cop)      |
//   +-----------------+-------------------------------+
//
// Baslatilmamis int'i OKUMAK undefined behavior'dir: program her sey
// yapabilir (genelde rastgele sayi basar, ama derleyici buna guvenmez).
// MSVC Debug bu alani 0xCC byte'lariyla doldurur, -858993460 gorursun;
// Release'de baska bir sey cikar.
//
// Cozum (modern C++): alana tanim yerinde deger ver. Buna default member
// initializer denir; object her olustugunda bu deger yazilir.

namespace demo1 {

class OtomobilRiskli {
public:
    std::string renk;   // kendini baslatir: ""
    int km;             // baslatilmaz: cop
};

class Otomobil {
public:
    std::string renk;   // ""
    int km = 0;         // default member initializer: her zaman 0
};

void calistir() {
    std::cout << "--- demo1: olusma anindaki degerler ---\n";

    OtomobilRiskli r;
    std::cout << "renk bos mu: " << std::boolalpha << r.renk.empty() << "\n";
    // std::cout << r.km << "\n";
    // UNDEFINED BEHAVIOR: baslatilmamis int okunuyor.
    // Dikkat: g++ -Wall -Wextra burada UYARI VERMEDI (test edildi).
    // Derleyici seni her zaman korumaz; cozum alani baslatmak.
    // MSVC Debug genelde -858993460 basar (0xCCCCCCCC).

    Otomobil o;
    std::cout << "guvenli: renk=\"" << o.renk << "\", km=" << o.km << "\n";
}

} // namespace demo1

// Bu sorunun kalici cevabi constructor: "object olustugu anda calisan
// kod". std::string'in bos baslamasi tam olarak kendi constructor'inin
// isidir. Siradaki konularda kendi class'imiza constructor yazacagiz.

// ============================================================================
// 2. oto2 = oto1;  KOPYALAMA: IKI OBJECT BAGLANIR MI?
// ============================================================================
// C#'tan gelen biri icin tuzak: C#'ta class referans tipidir; b = a;
// yazinca iki degisken AYNI object'i gosterir, birini degistirmek digerini
// de degistirir. C++'ta oyle DEGIL.
//
// C++'ta object bir degerdir (int gibi). oto2 = oto1; satiri derleyicinin
// otomatik urettigi bir atama calistirir: oto1'in HER alani oto2'nin
// karsilik gelen alanina kopyalanir. string alani icin bu, karakterlerin
// de kopyalanmasi demektir (string kendi bellegini ayri tutar).
//
//   oto2 = oto1;  sonrasi:        oto1.renk = "kirmizi"; sonrasi:
//   oto1: renk="siyah" km=100     oto1: renk="kirmizi" km=100
//   oto2: renk="siyah" km=100     oto2: renk="siyah"   km=100  <- etkilenmedi

namespace demo2 {

class Otomobil {
public:
    std::string renk;
    int km = 0;
};

void calistir() {
    std::cout << "--- demo2: kopyalama ---\n";
    Otomobil oto1;
    oto1.renk = "siyah";
    oto1.km = 100;

    Otomobil oto2;
    oto2 = oto1;             // alan alan kopya

    oto1.renk = "kirmizi";   // sadece oto1'in string'i degisir
    std::cout << "oto1: " << oto1.renk << "\n";
    std::cout << "oto2: " << oto2.renk << "\n";

    Otomobil oto3 = oto1;    // ayni fikir, olusurken kopya (copy init)
    std::cout << "oto3: " << oto3.renk << "\n";
}

} // namespace demo2

// C#'taki "iki isim, tek object" davranisini C++'ta istiyorsan bunu acikca
// soylersin: referans (Otomobil& r = oto1;) veya pointer
// (Otomobil* p = &oto1;). Bir sonraki bolum bu.

// ============================================================================
// 3. OBJECT'E POINTER VE REFERANSLA ERISMEK
// ============================================================================
// Bolum 15'teki struct pointer'iyla birebir ayni. Fark yok, cunku class
// derleyici icin struct'tir (001 bolum 2).
//
//   Otomobil* p = &oto1;   p'nin ICINDE oto1'in adresi var (tip: Otomobil*)
//   p->renk                "p'nin gosterdigi object'in renk alani"
//                          = (*p).renk
//   Otomobil& r = oto1;    r, oto1'in ikinci adi. Yeni object YOK.
//   r.renk                 = oto1.renk
//
// Hatirlatma (bilinen tuzak): once TIPE bak. p bir adres tutar, p->renk
// bir string'dir. "p kirmizi" denmez; "p'nin gosterdigi object kirmizi".

namespace demo3 {

class Otomobil {
public:
    std::string renk;
};

void calistir() {
    std::cout << "--- demo3: pointer ve referans ---\n";
    Otomobil oto1;
    oto1.renk = "siyah";

    Otomobil* p = &oto1;
    p->renk = "mavi";              // oto1'in kendisi degisir
    std::cout << "p ile sonra oto1: " << oto1.renk << "\n";

    Otomobil& r = oto1;
    r.renk = "yesil";              // yine oto1'in kendisi
    std::cout << "r ile sonra oto1: " << oto1.renk << "\n";

    std::cout << "p == &oto1 : " << std::boolalpha << (p == &oto1)
              << ", &r == &oto1 : " << (&r == &oto1) << "\n";
}

} // namespace demo3

// ============================================================================
// 4. OBJECT'I FONKSIYONA VERMEK: KOPYA, REFERANS, CONST REFERANS
// ============================================================================
// Bolum 18'de struct'i fonksiyona kopya ve referansla verdin. Class icin
// kural ayni, ama artik MALIYETI de hesaba kat:
//
//   void boya(Otomobil o)        o, cagiranin object'inin KOPYASI.
//                                Gizli satir: Otomobil o = oto1;
//                                (bolum 15: parametre arguman ile baslatilir)
//                                Degisiklik kopyada kalir; string'in
//                                karakterleri de kopyalanir (bedava degil).
//   void boya(Otomobil& o)       o = oto1'in kendisi. Degisiklik kalici.
//   void yazdir(const Otomobil& o)  kopya yok + degistirme yasak.
//                                Sadece okuyacak fonksiyon icin standart.
//
// Pratik kural: class object'leri fonksiyona neredeyse hic kopya ile
// verilmez. Degistirecekse &, sadece okuyacaksa const &.

namespace demo4 {

class Otomobil {
public:
    std::string renk;
};

void boyaKopya(Otomobil o)       { o.renk = "pembe"; }   // kopyayi boyar
void boyaRef(Otomobil& o)        { o.renk = "pembe"; }   // asil object'i boyar
void yazdir(const Otomobil& o) {
    // o.renk = "x";
    // g++: error: no match for 'operator=' (operand types are
    //      'const std::string' ... and 'const char [2]')
    //      (o const oldugu icin o.renk de const string; atanamaz)
    std::cout << "  renk: " << o.renk << "\n";
}

void calistir() {
    std::cout << "--- demo4: fonksiyona verme ---\n";
    Otomobil oto;
    oto.renk = "siyah";

    boyaKopya(oto);
    std::cout << "boyaKopya sonrasi:\n";
    yazdir(oto);                   // hala siyah

    boyaRef(oto);
    std::cout << "boyaRef sonrasi:\n";
    yazdir(oto);                   // pembe
}

} // namespace demo4

// ============================================================================
// 5. COK SAYIDA OBJECT: DIZI VE std::vector
// ============================================================================
// oto1, oto2, oto3 diye ayri ayri yazmak 100 araba icin olmaz.
//
//   Otomobil dizi[3];            sabit boyut, stack'te, bitisik bellek:
//                                dizi[1] tam dizi[0] + sizeof(Otomobil)
//                                adresinde (001'deki padding'in sebebi)
//   std::vector<Otomobil> v;     boyutu calisma aninda buyuyebilir,
//                                elemanlar heap'te, bellegi kendisi yonetir
//
// Gezerken bolum 9'daki ayrim burada onem kazanir:
//   for (Otomobil o : v)         her turda bir KOPYA: degisiklik kaybolur,
//                                her string bir kez daha kopyalanir
//   for (Otomobil& o : v)        elemanin kendisi: degistirebilirsin
//   for (const Otomobil& o : v)  elemanin kendisi, sadece okuma

namespace demo5 {

class Otomobil {
public:
    std::string renk;
};

void calistir() {
    std::cout << "--- demo5: dizi ve vector ---\n";

    Otomobil dizi[3];
    dizi[0].renk = "siyah";
    dizi[1].renk = "mavi";
    dizi[2].renk = "sari";
    std::cout << "bitisik mi: " << std::boolalpha
              << (reinterpret_cast<char*>(&dizi[1]) -
                  reinterpret_cast<char*>(&dizi[0])
                  == static_cast<std::ptrdiff_t>(sizeof(Otomobil)))
              << "\n";

    std::vector<Otomobil> v(3);    // 3 tane bos-renkli Otomobil
    v[0].renk = "siyah";
    v[1].renk = "mavi";
    v[2].renk = "sari";

    for (Otomobil o : v) o.renk = "X";          // kopyalari boyar
    std::cout << "kopya ile sonra v[0]: " << v[0].renk << "\n";

    for (Otomobil& o : v) o.renk += "!";        // asillari degistirir
    for (const Otomobil& o : v) std::cout << "  " << o.renk << "\n";
}

} // namespace demo5

// ============================================================================
// 6. IZ SURME ALISTIRMASI
// ============================================================================
// Calistirmadan once her satirdan sonra a, b, c'nin rengini yaz.
//
//   Otomobil a;  a.renk = "kirmizi";
//   Otomobil b = a;
//   Otomobil& c = a;
//   b.renk = "mavi";
//   c.renk = "yesil";
//   std::cout << a.renk << " " << b.renk << " " << c.renk;
//
// Cevap: "yesil mavi yesil". b bir kopya (bolum 2), a'dan bagimsiz.
// c ise a'nin ikinci adi (bolum 3); c'ye yazmak a'ya yazmaktir.
// Ilk degerden okursan (kirmizi kirmizi kirmizi) yanilirsin: her satiri
// izle ve once c'nin TIPINE bak: Otomobil& = yeni object yok.

namespace demo6 {

class Otomobil {
public:
    std::string renk;
};

void calistir() {
    std::cout << "--- demo6: iz surme ---\n";
    Otomobil a;  a.renk = "kirmizi";
    Otomobil b = a;
    Otomobil& c = a;
    b.renk = "mavi";
    c.renk = "yesil";
    std::cout << a.renk << " " << b.renk << " " << c.renk << "\n";
}

} // namespace demo6

int main() {
    demo1::calistir();
    demo2::calistir();
    demo3::calistir();
    demo4::calistir();
    demo5::calistir();
    demo6::calistir();
    return 0;
}

// Not: endl "\n" yazar VE cikti tamponunu bosaltir
// (flush). Dongude her satirda flush yavaslatir; bu notta "\n" kullanildi.

// CIKTI (g++ -std=c++17 -Wall -Wextra):
// --- demo1: olusma anindaki degerler ---
// renk bos mu: true
// guvenli: renk="", km=0
// --- demo2: kopyalama ---
// oto1: kirmizi
// oto2: siyah
// oto3: kirmizi
// --- demo3: pointer ve referans ---
// p ile sonra oto1: mavi
// r ile sonra oto1: yesil
// p == &oto1 : true, &r == &oto1 : true
// --- demo4: fonksiyona verme ---
// boyaKopya sonrasi:
//   renk: siyah
// boyaRef sonrasi:
//   renk: pembe
// --- demo5: dizi ve vector ---
// bitisik mi: true
// kopya ile sonra v[0]: siyah
//   siyah!
//   mavi!
//   sari!
// --- demo6: iz surme ---
// yesil mavi yesil
