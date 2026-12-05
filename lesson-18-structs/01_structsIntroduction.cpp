// ============================================================================
// structs.cpp  -  STRUCT'A GIRIS (C tipi struct, C++ sozdizimi ile)
// ============================================================================
//
// ---------------------------------------------------------------------------
// 0. HARITA VE OKUMA ROTASI
// ---------------------------------------------------------------------------
// Konunun dayandigi kavram ciftleri (once bunlar net olmali):
//   - TIP  vs  NESNE      : struct tanimi bir "kalip"tir, bellek ayirmaz.
//                           Degisken (nesne) tanimlaninca bellek ayrilir.
//   - TANIM vs ERISIM     : uye tanim icinde yazilir, nesne uzerinden
//                           nokta (.) ile erisilir.
//   - DEGER vs REFERANS   : C++'ta struct degisken BIZZAT veridir.
//                           Atama = tum uyelerin kopyalanmasi.
//
// Bolumler:
//   1. Struct nedir, neden var                         [ANLA]
//   2. Tanimlama ve uyeler (member)                    [CEKIRDEK]
//   3. Nesne olusturma ve ilk deger verme              [CEKIRDEK]
//   4. Uye erisimi: nokta operatoru                    [CEKIRDEK]
//   5. Atama ve kopyalama (deger semantigi)            [CEKIRDEK]
//   6. Bellekte struct: sizeof ve padding              [ANLA]
//   7. C ile farklar: typedef ve 'struct' anahtar kel. [REFERANS]
//
// Okuma rotasi:
//   - 1. gecis (kod yazmaya yeter, burada durabilirsin): 2 -> 3 -> 4 -> 5
//   - 2. gecis (neden boyle oldugunu anlamak):           1 -> 6
//   - Asla ezberlenmez:                                  7
//
// Her seyi unutursan sunlari tut:
//   1) struct = iliskili verileri tek tipte toplayan kullanici tanimli tip;
//      tanimin sonunda ';' zorunlu.
//   2) Uyeye 'nesne.uye' ile erisilir; nesneyi Ogrenci o{...} ile baslat.
//   3) a = b; tum uyeleri kopyalar -> a ile b birbirinden bagimsizdir.
//
// Takilirsan: okumayi birak, kucuk bir struct yaz, derleyici hatasini oku.
// ============================================================================

#include <iostream>
#include <string>

// ---------------------------------------------------------------------------
// 1. STRUCT NEDIR, NEDEN VAR   [ANLA]
// ---------------------------------------------------------------------------
// Problem: bir ogrenciyi temsil etmek icin ayri ayri degiskenler:
//     std::string ad1;  int no1;  double ort1;
//     std::string ad2;  int no2;  double ort2;
// Bu verilerin "ayni ogrenciye ait oldugu" bilgisi sadece isimlerde yasar;
// derleyici bunu bilmez. Fonksiyona gondermek 3 parametre, 100 ogrenci
// 300 degisken demektir.
//
// Cozum: struct, iliskili verileri TEK BIR TIP altinda toplar. Artik
// "Ogrenci" bir tiptir; int veya double gibi kullanilir.
//
// Paralel (fizik/MATLAB): bir parcacigin durumu = (x, y, vx, vy, m).
// MATLAB'da p.x, p.vx seklinde struct kullanmissin; mantik ayni.
// Fark: C++'ta alanlar DERLEME ANINDA sabittir, sonradan alan eklenemez,
// her alanin tipi bellidir. Bu sayede derleyici boyutu ve yerlesimi bilir.
//
// Paralel (C#): C#'ta struct deger tipi (value type), class referans
// tipidir. C++'ta BU AYRIM YOKTUR: hem struct hem class deger tipidir.
// C++'ta struct ile class arasindaki tek fark varsayilan erisim
// (struct: public, class: private). Bu OOP bolumunde gelecek.

// ---------------------------------------------------------------------------
// 2. TANIMLAMA VE UYELER   [CEKIRDEK]
// ---------------------------------------------------------------------------
// struct <TipAdi> { <uye tanimlari> };
//   - Suslu parantez icindeki her degisken bir "uye" (member).
//   - Tanim bir KALIPTIR: bu satirlar hicbir bellek ayirmaz.
//   - Kapanis '}' sonrasindaki ';' ZORUNLU. Sebep: C mirasi; '}' ile ';'
//     arasina dogrudan degisken adi yazilabildigi icin (struct X {...} a;)
//     derleyici tanimin bittigini ';' ile anlar.
//   - Varsayilan uye degeri (= 0 gibi) C++11 ile geldi. Verilmezse int ve
//     double uyeler yerel nesnede COP (belirsiz) deger tasir; okumak
//     undefined behavior'dur. Bu yuzden modern pratikte varsayilan ver.

struct Ogrenci
{
    std::string ad;          // std::string kendi default ctor'u ile "" olur
    int         no  = 0;     // varsayilan uye degeri (default member init.)
    double      ort = 0.0;
};

// HATA ORNEGI: ';' unutulursa
// struct Hatali { int x; }      <- ';' yok
// int main() { ... }
// HATA (g++): expected ';' after struct definition

// ---------------------------------------------------------------------------
// 3. NESNE OLUSTURMA VE ILK DEGER VERME   [CEKIRDEK]
// ---------------------------------------------------------------------------
// Tip tanimlandiktan sonra 'Ogrenci' tipinde degisken olusturulur. Bu anda
// stack'te sizeof(Ogrenci) kadar yer ayrilir.
//
// Yollar:
//   Ogrenci a;                       -> uyeler varsayilan degerleriyle
//   Ogrenci b{"Ayse", 101, 3.45};    -> uyeler TANIM SIRASIYLA doldurulur
//   Ogrenci c{"Mehmet"};             -> eksik kalanlar varsayilana duser
//   Ogrenci d{};                     -> hepsi varsayilan
//
// Sira kurali: {} icindeki degerler uyelerin struct icinde yazildigi
// SIRAYA gore eslesir, isimle degil. Uye sirasini degistirirsen tum
// baslatmalar sessizce kayabilir (tipler uyumluysa hata bile vermez).
// C++20'de {.ad = "Ayse", .no = 101} (designated initializer) gelir;
// biz C++17 hedefliyoruz, kullanmiyoruz.
//
// Neden {} (brace init)? Daraltmaya (narrowing) izin vermez:
//   Ogrenci e{"Ali", 3.7, 2.0};   <- 3.7 double, 'no' int
//   HATA (g++): narrowing conversion of '3.7000000000000002e+0' from
//               'double' to 'int'

namespace bolum3
{
    void ogrenciYaz(const Ogrenci& o)
    {
        std::cout << "  ad=\"" << o.ad << "\"  no=" << o.no
                  << "  ort=" << o.ort << '\n';
    }

    void demo()
    {
        std::cout << "[3] Ilk deger verme\n";
        Ogrenci a;                       // tamami varsayilan / tanimlarken varsayilan degerlerini vermezsen cop deger atar.
        Ogrenci b{"Ayse", 101, 3.45};    // sirayla: ad, no, ort
        Ogrenci c{"Mehmet"};             // no=0, ort=0.0
        Ogrenci d{};                     // tamami varsayilan / tanimlarken varsayilan deger atamasan bile varsayilan baslatir.

        
        ogrenciYaz(a);
        ogrenciYaz(b);
        ogrenciYaz(c);
        ogrenciYaz(d);
    }
}
// Not: ogrenciYaz'daki 'const Ogrenci&' fonksiyonlarla struct dersinde
// (91) detayli gelecek. Simdilik: kopyalamadan, degistirmeden okur.

// ---------------------------------------------------------------------------
// 4. UYE ERISIMI: NOKTA OPERATORU   [CEKIRDEK]
// ---------------------------------------------------------------------------
// nesne.uye  -> o nesnenin o uyesi. Hem okunur hem yazilir.
// Uye, normal bir degisken gibi davranir: ++, +=, cin >> hepsi calisir.
//
// Derleyici 'b.no' gordugunde: b'nin baslangic adresi + 'no'nun struct
// icindeki sabit ofseti. Bu ofset derleme aninda bilinir; calisma aninda
// arama YOKTUR (MATLAB struct'indan farki burada, orada alan adi
// calisma aninda cozulur).
//
// HATA ORNEGI: olmayan uye
//   b.isim = "X";
//   HATA (g++): 'struct Ogrenci' has no member named 'isim'

namespace bolum4
{
    void demo()
    {
        std::cout << "[4] Uye erisimi\n";
        Ogrenci b;
        b.ad  = "Zeynep";      // yazma
        b.no  = 202;
        b.ort = 2.90;

        b.ort += 0.25;         // uye normal degisken gibi islem gorur
        ++b.no;                // '.' onceligi '++'dan yuksek: ++(b.no)

        std::cout << "  " << b.ad << " / " << b.no << " / " << b.ort << '\n';
    }
}

// ---------------------------------------------------------------------------
// 5. ATAMA VE KOPYALAMA (DEGER SEMANTIGI)   [CEKIRDEK]
// ---------------------------------------------------------------------------
// Ogrenci y = x;   veya   y = x;
//   -> x'in TUM uyeleri tek tek y'ye kopyalanir (memberwise copy).
//   -> x ve y bellekte IKI AYRI blok. Birini degistirmek digerini etkilemez.
//
// C# (Unity) beyni icin kritik nokta: C#'ta class ise 'y = x' ayni nesneye
// ikinci bir referans olurdu. C++'ta struct da class da DEGER tasir;
// paylasim istiyorsan bunu acikca referans (&) veya pointer (*) ile
// soylemen gerekir.
//
// Dikkat: uye bir pointer ise kopyalanan ADRESTIR, gosterdigi veri degil
// (shallow copy). Bu kursun ilerideki "Shallow/Deep Copy" sinavlarinin
// konusu; buradaki std::string kendi verisini kendisi kopyaladigi icin
// sorun cikarmaz.
//
// Karsilastirma: 'x == y' struct'lar icin OTOMATIK TANIMLI DEGILDIR.
//   if (x == y) {}
//   HATA (g++): no match for 'operator==' (operand types are 'Ogrenci'
//               and 'Ogrenci')
// Uye uye karsilastir veya operator overloading kullan.

namespace bolum5
{
    void demo()
    {
        std::cout << "[5] Kopyalama\n";
        Ogrenci x{"Can", 303, 3.10};
        Ogrenci y = x;          // kopya: y bagimsiz bir nesne

        y.ad  = "Can (kopya)";
        y.ort = 1.00;

        std::cout << "  x: " << x.ad << " " << x.ort << '\n';   // degismedi
        std::cout << "  y: " << y.ad << " " << y.ort << '\n';   
        std::cout << "  &x != &y ? " << std::boolalpha          //std::cout << (&x != &y); // 1    (adresler farklı: doğru)
                  << (&x != &y) << std::noboolalpha << '\n';    //std::cout << (&x == &y); // 0    (adresler aynı değil: yanlış)
                                                                //std::cout << std::boolalpha << (&x != &y);  // true
    }
}

// ---------------------------------------------------------------------------
// 6. BELLEKTE STRUCT: SIZEOF VE PADDING   [ANLA]
// ---------------------------------------------------------------------------
// Uyeler bellekte YAZILDIKLARI SIRAYLA, art arda durur. Ama aralarina
// derleyici bos bayt (padding) ekleyebilir. Sebep: CPU, ornegin 4 baytlik
// int'i 4'un katlarindaki adreslerden daha hizli/dogal okur (alignment).
//
//   struct Kotu { char a; int b; char c; };
//
//   ofset: 0    1  2  3   4 5 6 7   8    9 10 11
//          [a] [ pad   ] [  b    ] [c] [ pad  ]   -> sizeof = 12
//
//   struct Iyi  { int b; char a; char c; };
//
//   ofset: 0 1 2 3   4    5    6 7
//          [  b  ]  [a]  [c] [pad]                 -> sizeof = 8
//
// Ayni veri, sadece siralama farkiyla %33 daha az bellek. 10.000 elemanli
// bir dizide (oyun motorunda parcacik sistemi gibi) bu cache'e sigan veri
// miktarini dogrudan etkiler.
// Kural: tipik platformlarda buyukten kucuge siralamak padding'i azaltir.
// Kesin degerler platforma bagli; bu yuzden ezberleme, sizeof ile olc.

namespace bolum6
{
    struct Kotu { char a; int b; char c; };
    struct Iyi  { int b; char a; char c; };

    void demo()
    {
        std::cout << "[6] sizeof ve padding\n";
        std::cout << "  char+int+char ham toplam = "
                  << sizeof(char) + sizeof(int) + sizeof(char) << '\n';
        std::cout << "  sizeof(Kotu)    = " << sizeof(Kotu) << '\n';
        std::cout << "  sizeof(Iyi)     = " << sizeof(Iyi)  << '\n';
        std::cout << "  sizeof(Ogrenci) = " << sizeof(Ogrenci)
                  << "  (string'in boyutu derleyiciye bagli)\n";
    }
}

// ---------------------------------------------------------------------------
// 7. C ILE FARKLAR: TYPEDEF VE 'struct' ANAHTAR KELIMESI   [REFERANS]
// ---------------------------------------------------------------------------
// !! Bu bolum eski C kodu okurken lazim. Akilda tutulacak tek kural:
//    C++'ta degisken tanimlarken 'struct' yazmana ve typedef'e gerek yok.
//
// C'de struct adi ayri bir "etiket" (tag) alanindadir; tip olarak
// kullanmak icin her seferinde 'struct' yazmak gerekir:
//     struct Nokta p;                       // C'de zorunlu
// Bundan kurtulmak icin C kodunda su kalip yaygindir:
//     typedef struct { int x; int y; } Nokta;
//     Nokta p;
//
// C++'ta struct adi dogrudan tip adidir:
//     Nokta p;          // yeterli
//     struct Nokta q;   // hala gecerli (C uyumlulugu), ama gereksiz
// Bu yuzden kurs "typedef kullanilmaz" diyor: C++'ta isi yok. Bir tipe
// takma ad gerekiyorsa modern C++'ta 'using YeniAd = EskiTip;' kullanilir.

namespace bolum7
{
    struct Nokta { int x = 0; int y = 0; };

    void demo()
    {
        std::cout << "[7] C ve C++ sozdizimi\n";
        Nokta p{3, 4};           // C++ yolu
        struct Nokta q{5, 6};    // C tarzi, C++'ta da derlenir
        std::cout << "  p=(" << p.x << "," << p.y << ")"
                  << "  q=(" << q.x << "," << q.y << ")\n";
    }
}

// ---------------------------------------------------------------------------
// main: tum bolumlerin demolarini sirayla calistirir
// ---------------------------------------------------------------------------
int main()
{
    bolum3::demo();
    bolum4::demo();
    bolum5::demo();
    bolum6::demo();
    bolum7::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra structs.cpp -o program
