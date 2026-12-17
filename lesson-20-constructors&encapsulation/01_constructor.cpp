// HARITA
// 19/02'de gorduk: object olustugu anda int alan cop deger tasir, string ise
// kendini bosaltir; cunku string'in bir "baslangic kodu" var. Bu not o
// baslangic kodunun kendisini acar: constructor.
//   1. Otomobil oto1("Mavi","BMW",200); satirinda adim adim ne oluyor?
//   2. Derleyicinin yazdigi default constructor ve onu ne zaman SILDIGI.
//   3. Parametreli constructor + overloading: secim derleme zamaninda, .obj
//      icinde her biri ayri isimli ayri bir fonksiyon.
//   4. Govdede atama ile baslatma ayni sey degil: member initializer list.
//
// Her sey unutulursa akilda kalacak 3 cumle:
//   1. Constructor bellek AYIRMAZ. Yer once ayrilir (stack'te ya da heap'te),
//      constructor o adres uzerinde (gizli this ile) calisan bir fonksiyondur.
//      Object'in omru constructor BITTIGINDE baslar.
//   2. Tek bir constructor bile yazarsan derleyici parametresiz olani artik
//      uretmez; Otomobil x; derlenmez (C2512).
//   3. Uyeler constructor'in { suslu parantezi } acilmadan ONCE kurulur.
//      Govdedeki = atamadir; baslatma yeri initializer list'tir.
//
// Onkosul: 19/01 (gizli this), 19/02 (alanlarin baslangic degeri),
// 19/03 (.h/.cpp, .obj, linker, dumpbin), bolum 8 (function overloading).

#include <iostream>
#include <string>

// ============================================================================
// 1. Otomobil oto1("Mavi", "BMW", 200); SATIRINDA NE OLUYOR?
// ============================================================================
// Constructor: class ile AYNI isimde, donus tipi OLMAYAN uye fonksiyon.
// Object olusturulurken derleyici onu otomatik cagirir; sen elle cagiramazsin.
//
// main icindeki o tek satir derleyicinin gozunde su adimlardir:
//
//   a) YER: main'in stack frame'inde sizeof(Otomobil) kadar yer zaten
//      ayrilmistir (fonksiyon girisinde, tum yerel degiskenlerle birlikte).
//      Burada henuz object YOK, sadece ham byte'lar var.
//   b) ARGUMANLAR: "Mavi" bir string literal'dir, tipi const char[5],
//      fonksiyona giderken const char*'a doner. Parametre std::string
//      oldugu icin derleyici string'in kendi constructor'ini cagirip GECICI
//      (temporary) bir std::string kurar. "BMW" icin de ayni. 200 zaten int.
//   c) CAGRI: Otomobil::Otomobil(std::string, std::string, int) cagrilir,
//      gizli ilk argumani this = &oto1 (19/01'deki gibi). MSVC x64'te this
//      RCX register'inda gider.
//   d) Constructor once uyeleri kurar (bolum 4), sonra govdesini calistirir.
//   e) Constructor donunce oto1 YASAYAN bir object olur. Gecici string'ler
//      satirin (full-expression) sonunda yok edilir.
//
//   stack:  [ oto1 icin ham byte'lar ] --ctor(this=&oto1)--> [ renk|model|beygir ]
//              omur baslamadi                                  omur basladi
//
// demo1 bunu iz (trace) basarak gosterir: Iz tipinin constructor'i her
// kuruldugunda adresini yazar. Iz'in adresi, onu iceren object'in icinde
// cikiyor: yer once vardi, constructor oraya kurdu.

namespace demo1 {

struct Iz {
    Iz(const char* ad) { std::cout << "  Iz(" << ad << ") kuruldu @" << this << "\n"; }
};

class Otomobil {
public:
    Iz iz;
    int beygir;
    Otomobil(int b) : iz("oto.iz"), beygir(b) {
        std::cout << "  Otomobil govdesi, this=" << this << "\n";
    }
};

void calistir() {
    std::cout << "--- demo1: once yer, sonra constructor ---\n";
    Otomobil oto1(200);
    std::cout << "  &oto1      =" << &oto1 << "\n";
    std::cout << "  &oto1.iz   =" << &oto1.iz << " (oto1'in icinde)\n";
}

} // namespace demo1

// ============================================================================
// 2. DEFAULT CONSTRUCTOR: DERLEYICININ YAZDIGI VE SILDIGI
// ============================================================================
// Default constructor = arguman almadan cagrilabilen constructor.
// 19/02'de hic constructor yazmadik ama Otomobil oto1; derlendi. Cunku hic
// constructor yoksa derleyici kendisi bir tane uretir (implicit default
// constructor). Ne yapar? Her uyeyi KENDI default'u ile kurar:
//   - std::string uyesi -> string'in default constructor'i -> ""
//   - int uyesi          -> hicbir sey (cop), ama default member
//                           initializer varsa (int beygir = 0;) o yazilir.
//
// KURAL: class'a herhangi bir constructor yazdigin anda derleyici bu
// parametresizi URETMEZ. Mantigi: "Otomobil'i renk/model/beygir vermeden
// kurmak anlamsiz" dedin; derleyici bunu bir karar sayar.
//
//   class Otomobil {
//   public:
//       Otomobil(std::string r, std::string m, int b);
//   };
//   Otomobil oto4;   // MSVC: error C2512: 'Otomobil': no appropriate
//                    //       default constructor available
//                    // (g++: no matching function for call to 'Otomobil::Otomobil()')
//
// Ikisini birden istiyorsan parametresizi geri istemenin modern yolu:
//       Otomobil() = default;
// Bu "derleyicinin uretecegi halini ver" demektir; uyeler default member
// initializer'larindan baslar. Bos govdeli Otomobil() {} yazmak da derlenir,
// ama = default niyeti acikca soyler ve tipi daha basit tutar.

namespace demo2 {

class Otomobil {
public:
    std::string renk = "belirsiz";
    int beygir = 0;
    Otomobil() = default;                              // geri istedik
    Otomobil(std::string r, int b) : renk(r), beygir(b) {}
};

void calistir() {
    std::cout << "--- demo2: default constructor ---\n";
    Otomobil a;                 // = default olani: initializer'lar devrede
    Otomobil b("Mavi", 200);
    std::cout << "  a: " << a.renk << " " << a.beygir << "\n";
    std::cout << "  b: " << b.renk << " " << b.beygir << "\n";
    // DIKKAT: Otomobil c(); bir object DEGIL, Otomobil donduren c adinda bir
    // fonksiyon BILDIRIMIDIR ("most vexing parse"). Parametresiz kurmak icin
    // Otomobil c; ya da Otomobil c{}; yaz. (MSVC uyarisi: C4930)
}

} // namespace demo2

// ============================================================================
// 3. CONSTRUCTOR OVERLOADING: SECIM DERLEME ZAMANINDA
// ============================================================================
// Bir class'ta birden fazla constructor olabilir; bolum 8'deki function
// overloading'in aynisidir: imza (parametre tipleri ve sayisi) farkli
// olmali. Hangisinin cagrilacagina DERLEYICI, argumanlara bakarak karar
// verir. Program calisirken "secim" diye bir adim yoktur; .obj dosyasina
// dogrudan secilen fonksiyonun adresine call yazilir.
//
// Linker icin ayni isimli iki fonksiyon olamaz. Bu yuzden derleyici her
// constructor'a imzasini da iceren ayri bir isim verir (name mangling /
// MSVC'de "decorated name"). Asagidaki Nokta icin MSVC x64 isimleri:
//
//   Nokta()          -> ??0Nokta@@QEAA@XZ      (??0 = constructor, X = parametre yok)
//   Nokta(int)       -> ??0Nokta@@QEAA@H@Z     (H = int)
//   Nokta(int, int)  -> ??0Nokta@@QEAA@HH@Z
//
// Gormek icin (19/03'teki dumpbin deneyi gibi):
//   cl /c /EHsc 01_constructor.cpp
//   dumpbin /symbols 01_constructor.obj | findstr Nokta
// undname "??0Nokta@@QEAA@HH@Z" yazarsan geri cozer:
//   public: __cdecl Nokta::Nokta(int,int)
// (g++ karsiligi: _ZN5NoktaC1Eii, nm ile gorulur.)

namespace demo3 {

class Nokta {
public:
    int x = 0, y = 0;
    Nokta() { std::cout << "  Nokta()\n"; }
    Nokta(int v) : x(v), y(v) { std::cout << "  Nokta(int)\n"; }
    Nokta(int x_, int y_) : x(x_), y(y_) { std::cout << "  Nokta(int,int)\n"; }
};

void calistir() {
    std::cout << "--- demo3: overloading ---\n";
    Nokta a;          // 0 arguman
    Nokta b(5);       // 1 int
    Nokta c(3, 4);    // 2 int
    std::cout << "  a=(" << a.x << "," << a.y << ") b=(" << b.x << "," << b.y
              << ") c=(" << c.x << "," << c.y << ")\n";
}

} // namespace demo3

// ============================================================================
// 4. GOVDEDE ATAMA vs MEMBER INITIALIZER LIST
// ============================================================================
// Kursun yazdigi hali:
//
//   Otomobil(std::string _renk, std::string _model, int _beygir) {
//       renk = _renk;  model = _model;  beygirGucu = _beygir;
//   }
//
// Calisir, ama { acildiginda uyeler ZATEN KURULMUSTUR. Siralama sudur:
//   1) her uye, class'ta YAZILDIGI SIRAYLA kurulur:
//        - initializer list'te varsa oradaki degerle,
//        - yoksa default member initializer ile (int beygirGucu = 0;),
//        - o da yoksa kendi default'u ile (string -> "", int -> cop).
//   2) SONRA govde calisir.
// Yani yukaridaki kodda renk once "" olarak kurulur, sonra govdede ikinci
// bir islemle "Mavi" ATANIR. Iki is, biri bosa.
//
// Initializer list uyeyi dogrudan istenen degerle KURAR:
//
//   Otomobil(std::string r, std::string m, int b)
//       : renk(r), model(m), beygirGucu(b) {}
//
// string icin bu sadece verim farkidir. Ama bazi uyeler atanAMAZ, sadece
// kurulabilir; onlar icin initializer list ZORUNLUDUR:
//   - const uye       (const int sasiNo;   atama C3892/C2166 hatasi)
//   - referans uye    (int& r;  bagsiz referans olamaz)
//   - default constructor'i olmayan class tipinde uye (demo1'deki Iz gibi:
//     Iz(const char*) var, Iz() yok; initializer list'ten cikarirsan C2512)
//
// TUZAK: kurulma sirasi initializer list'teki yaziliş sirasi DEGIL, class
// icindeki bildirim sirasidir. Bir uyeyi digerinden hesapliyorsan siraya
// dikkat. (g++ -Wall bunu -Wreorder ile uyarir; MSVC'de C5038, /Wall ile.)
// Ornek: class'ta sira renk, model, beygirGucu, ModelY iken
//   : renk(_renk), model(_model), ModelY(_my), beygirGucu(_beygir)
// yazilsa bile beygirGucu, ModelY'den ONCE kurulur. Burada zararsiz (biri
// digerinden hesaplanmiyor), ama listeyi her zaman bildirim sirasiyla yaz.
//
// Initializer list'te parametre uyeyle ayni adi tasiyabilir: renk(renk)
// icinde parantez DISI uye, ICI parametredir; govdedeki renk = renk;
// tuzagi (02 bolum 5) burada olmaz.
//
// demo4 ayni sonucu iki yolla kurar ve string uyesinin kac kez
// dokunuldugunu iz ile gosterir.

namespace demo4 {

struct Ad {
    std::string s;
    Ad() { std::cout << "    Ad() bos kuruldu\n"; }
    Ad(const char* p) : s(p) { std::cout << "    Ad(\"" << s << "\") kuruldu\n"; }
    Ad& operator=(const char* p) { s = p; std::cout << "    Ad = \"" << s << "\" atandi\n"; return *this; }
};

class GovdedeAtama {
public:
    Ad renk;
    GovdedeAtama(const char* r) {
        std::cout << "    { govde basladi }\n";
        renk = r;
    }
};

class InitList {
public:
    Ad renk;
    const int sasiNo;                     // sadece initializer list ile
    InitList(const char* r, int no) : renk(r), sasiNo(no) {
        std::cout << "    { govde basladi }\n";
    }
};

void calistir() {
    std::cout << "--- demo4: atama vs initializer list ---\n";
    std::cout << "  GovdedeAtama:\n";
    GovdedeAtama a("Mavi");
    std::cout << "  InitList:\n";
    InitList b("Mavi", 42);
    std::cout << "  b.sasiNo=" << b.sasiNo << "\n";
}

} // namespace demo4

int main() {
    demo1::calistir();
    demo2::calistir();
    demo3::calistir();
    demo4::calistir();
    return 0;
}

// CIKTI (adresler her calismada farkli):
// --- demo1: once yer, sonra constructor ---
//   Iz(oto.iz) kuruldu @000000A1B2CFF6E4
//   Otomobil govdesi, this=000000A1B2CFF6E4
//   &oto1      =000000A1B2CFF6E4
//   &oto1.iz   =000000A1B2CFF6E4 (oto1'in icinde)
// (Iz bos bir struct ve ilk uye oldugu icin adresi oto1 ile ayni.)
// --- demo2: default constructor ---
//   a: belirsiz 0
//   b: Mavi 200
// --- demo3: overloading ---
//   Nokta()
//   Nokta(int)
//   Nokta(int,int)
//   a=(0,0) b=(5,5) c=(3,4)
// --- demo4: atama vs initializer list ---
//   GovdedeAtama:
//     Ad() bos kuruldu
//     { govde basladi }
//     Ad = "Mavi" atandi
//   InitList:
//     Ad("Mavi") kuruldu
//     { govde basladi }
//   b.sasiNo=42
