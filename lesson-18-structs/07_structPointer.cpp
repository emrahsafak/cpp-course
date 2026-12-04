// 0. HARITA
//
// TEMEL CIFTLER (konu bunlara dayanir; bulanik kalirsa asagisi anlasilmaz)
//   NESNE      vs ADRES     : nesne verinin kendisidir, adres o verinin bellekteki
//                             yer numarasidir. Pointer, adres tutan degiskendir.
//   p          vs *p        : p adresin kendisi, *p o adreste duran nesnedir.
//   .          vs ->        : '.' nesneden uyeye, '->' pointer'dan uyeye gider.
//   POINTER    vs REFERANS  : ikisi de orijinale ulastirir. Referans bir nesnenin
//                             ikinci adidir; pointer ayri bir adres degiskenidir.
//   & (bildirim) vs & (ifade): tip yazarken & referans kurar, deger onunde & adres alir.
//
// BOLUMLER
//   1. Bellek modeli: nesne, adres, pointer              [ANLA]
//   2. Sembollerin iki yuzu: & ve *                      [CEKIRDEK]
//   3. Uye erisimi: . ve ->                              [CEKIRDEK]
//   4. Pointer'i yonlendirmek, pointer ile yazmak        [CEKIRDEK]
//   5. Fonksiyona gondermek: kopya, referans, pointer    [CEKIRDEK]
//   6. nullptr ve gecersiz (dangling) pointer            [CEKIRDEK]
//   7. '->' aslinda "adres + ofset"                      [ANLA]
//   8. Pointer ve referans: karsilastirma, const yeri    [REFERANS]
//
// OKUMA ROTASI
//   1. gecis (kod yazmaya yeter, burada durabilirsin): 2 -> 3 -> 4 -> 5 -> 6
//   2. gecis (neden boyle oldugunu anlamak):           1 -> 7
//   Asla ezberlenmez:                                  8
//
// Her seyi unutursan sunlari tut:
//   1) Pointer bir adres tutar: Ogrenci* p = &nesne;  Uyeye p->uye ile erisilir.
//   2) Pointer uzerinden yazmak ORIJINALI degistirir; pointer'a yeni adres atamak
//      hicbir nesneyi degistirmez, sadece pointer'in nereyi gosterdigini degistirir.
//   3) Pointer'i kullanmadan once bos mu bak: if (p). Gosterdigi nesne yasadigi
//      surece pointer gecerlidir; nesne olunce pointer cope doner.
//
// Takilirsan: okumayi birak, bir Ogrenci tanimla, adresini al, p->uye ile degistir,
// sonra nesneyi yazdir. Derleyici hatasini oku.

#include <iostream>
#include <string>
#include <cstddef>   // offsetof (bolum 7)
#include <type_traits>   // is_pointer (bolum 2)
using namespace std;

struct Ogrenci
{
    int    ogrenciNo   = 0;
    string isim;
    double notOrtalama = 0.0;
};

// ---------------------------------------------------------------------------
// 1. BELLEK MODELI: NESNE, ADRES, POINTER                                  [ANLA]
// ---------------------------------------------------------------------------
// Bellek, numarali bayt hucrelerinden olusan uzun bir seritdir. Her hucrenin
// numarasi onun ADRESI'dir. 'Ogrenci ogrenci1;' yazinca stack'te sizeof(Ogrenci)
// bayt'lik bir blok ayrilir; blogun ilk baytinin numarasi ogrenci1'in adresidir.
// Pointer, bu numarayi saklayan BASKA bir degiskendir:
//
//    adres        icerik
//    0x1000  +--------------------+
//            | ogrenci1           |  Ogrenci nesnesi: ogrenciNo, isim, notOrtalama
//            |   ...              |
//    0x1030  +--------------------+
//    0x1040  | ptr = 0x1000       |  Ogrenci* : yalnizca bir adres
//            +--------------------+  (adresler semboliktir)
//
// Iki ayri varlik var: veri (ogrenci1) ve veriyi gosteren adres (ptr). ptr'nin
// kendisi de bellekte yer kaplar, kendi adresi vardir.
//
// Pointer'in boyutu, gosterdigi nesnenin boyutundan bagimsizdir: 3 uyeli Ogrenci
// de, 100 uyeli bir struct da ayni boyutta bir adresle gosterilir (x64'te 8 bayt).
// Buyuk nesneleri kopyalamadan fonksiyonlara tasiyabilmenin sebebi budur.
//
// Paralel (C#): bir class degiskeni de bir tur adrestir, ama C# adresi gizler ve
// bellegi kendi yonetir. C++'ta adres gorunurdur, kullanimi ve gecerliligi senin
// sorumlulugundadir.

namespace bolum1
{
    void demo()
    {
        cout << "[1] Bellek modeli\n";
        Ogrenci ogrenci1 = { 101, "Ali Kaya", 85.5 };
        Ogrenci* ptr = &ogrenci1;

        cout << "  ptr == &ogrenci1 ? " << boolalpha << (ptr == &ogrenci1)
             << noboolalpha << '\n';
        cout << "  ptr'nin degeri (bir adres, her calistirmada farkli olabilir): "
             << ptr << '\n';
        cout << "  sizeof(ptr)      = " << sizeof(ptr) << " bayt (x64'te 8, x86'da 4)\n";
        cout << "  sizeof(Ogrenci)  = " << sizeof(Ogrenci)
             << " bayt (derleyiciye bagli; string'in boyutu degisir)\n";
    }
}

// ---------------------------------------------------------------------------
// 2. SEMBOLLERIN IKI YUZU: & VE *                                     [CEKIRDEK]
// ---------------------------------------------------------------------------
// Ayni iki isaret, nerede yazildiklarina gore farkli is yapar. Karisikligin
// kaynagi budur. Kural: isaret bir TIP ismine bitisikse bildirimdir ve tip kurar;
// bir DEGERIN onundeyse ifadedir ve islem yapar.
//
//   isaret  BILDIRIMDE (tip yazilirken)        IFADEDE (deger hesaplanirken)
//   ------  ---------------------------------  ------------------------------
//   &       Ogrenci& r = x;   r REFERANS       &x   x'in ADRESINI al
//   *       Ogrenci* p;       p POINTER        *p   p'nin gosterdigi NESNE
//
// '*p' islemine "dereference" denir: adrese git, oradaki nesneyi ver. 'Ogrenci
// kopya = *p;' o nesnenin bir KOPYASINI olusturur, orijinal degil.
//
// Bir referansin adresini alirsan, bagli oldugu nesnenin adresini alirsin: referans
// ayri bir nesne degil, ikinci addir.
//
// Dikkat: '*' her degiskene ayri yazilir.
//   Ogrenci* a, b;    // a POINTER, b ise Ogrenci NESNESIDIR
//   Ogrenci *a, *b;   // ikisi de pointer
//
// Adres almayi unutmak derleme hatasi verir:
//   Ogrenci ogrenci1;
//   Ogrenci* p = ogrenci1;
//   HATA (g++): cannot convert 'Ogrenci' to 'Ogrenci*' in initialization

namespace bolum2
{
    void demo()
    {
        cout << "[2] Sembollerin iki yuzu\n";
        Ogrenci ogrenci1 = { 101, "Ali Kaya", 85.5 };

        Ogrenci* p      = &ogrenci1;  // '*' bildirimde: pointer tipi; '&' ifadede: adres al
        Ogrenci& r      = ogrenci1;   // '&' bildirimde: referans, ogrenci1'in ikinci adi
        Ogrenci  kopya  = *p;         // '*' ifadede: gosterilen nesne -> KOPYA olusur

        kopya.ogrenciNo = 999;        // yalnizca kopya degisir
        r.ogrenciNo     = 555;        // r ogrenci1'in kendisidir: orijinal degisir

        cout << "  ogrenci1.ogrenciNo = " << ogrenci1.ogrenciNo << " (r ile 555 oldu)\n";
        cout << "  kopya.ogrenciNo    = " << kopya.ogrenciNo << " (orijinali etkilemedi)\n";
        cout << "  &r == p ? " << boolalpha << (&r == p) << noboolalpha
             << " (referansin adresi nesnenin adresidir)\n";

        Ogrenci* a, b;                // tuzak: yalnizca a pointer
        cout << "  Ogrenci* a, b;  a pointer mi? " << boolalpha
             << is_pointer<decltype(a)>::value
             << "   b pointer mi? " << is_pointer<decltype(b)>::value
             << noboolalpha << '\n';
        a = &b;                       // a'ya gecerli bir adres ver, bos birakma
        cout << "  a, b'yi gosteriyor mu? " << boolalpha << (a == &b) << noboolalpha << '\n';
    }
}

// ---------------------------------------------------------------------------
// 3. UYE ERISIMI: . VE ->                                             [CEKIRDEK]
// ---------------------------------------------------------------------------
// nesne.uye : nesnenin kendisi elindeyse.
// ptr->uye  : nesnenin ADRESI elindeyse. ptr->uye tam olarak (*ptr).uye demektir:
//             once adrese git (*ptr), sonra uyeyi al (.uye).
//
// Parantezler neden gerekli: '.' ve '->' operatorleri, tekli '*' ve '&' operatorlerinden
// DAHA YUKSEK onceliklidir. Yani
//   *ptr.ogrenciNo   ->  *(ptr.ogrenciNo)   : once ptr.ogrenciNo, sonra '*'
//   (*ptr).ogrenciNo ->  istedigin anlam
// '->' bu yuzden icat edilmistir: (*ptr).uye yazmanin okunakli kisaltmasi.
//
// Ayni sebeple '&ptr->uye' ifadesi '&(ptr->uye)' demektir: uyenin adresi.
//
// Hangi isareti kullanacagini derleyici denetler (yanlisini kabul etmez):
//   Ogrenci ogrenci1;                       Ogrenci* ptr = &ogrenci1;
//   ogrenci1->ogrenciNo;
//   HATA (g++): base operand of '->' has non-pointer type 'Ogrenci'
//   ptr.ogrenciNo;
//   HATA (g++): request for member 'ogrenciNo' in 'ptr', which is of pointer type
//               'Ogrenci*' (maybe you meant to use '->' ?)
//   *ptr.ogrenciNo;
//   HATA (g++): request for member 'ogrenciNo' in 'ptr', which is of pointer type
//               'Ogrenci*' (maybe you meant to use '->' ?)

namespace bolum3
{
    void demo()
    {
        cout << "[3] . ve ->\n";
        Ogrenci ogrenci1 = { 101, "Ali Kaya", 85.5 };
        Ogrenci* ptr = &ogrenci1;

        cout << "  ogrenci1.ogrenciNo : " << ogrenci1.ogrenciNo << '\n';
        cout << "  ptr->ogrenciNo     : " << ptr->ogrenciNo << '\n';
        cout << "  (*ptr).ogrenciNo   : " << (*ptr).ogrenciNo << "   (ptr-> ile ayni)\n";

        double* notAdresi = &ptr->notOrtalama;     // &(ptr->notOrtalama)
        *notAdresi = 90.0;                         // uyeye adresi uzerinden yaz
        cout << "  notAdresi uzerinden yazildi, ogrenci1.notOrtalama = "
             << ogrenci1.notOrtalama << '\n';
    }
}

// ---------------------------------------------------------------------------
// 4. POINTER'I YONLENDIRMEK, POINTER ILE YAZMAK                       [CEKIRDEK]
// ---------------------------------------------------------------------------
// Iki islem birbirine karistirilir, oysa tamamen farklidir:
//
//   ptr = &ogrenci2;           pointer'in DEGERI (gosterdigi adres) degisir.
//                              Hicbir Ogrenci nesnesi degismez, hicbiri kopyalanmaz.
//   ptr->notOrtalama = 90.0;   pointer'in gosterdigi NESNE degisir. Pointer ayni yeri
//                              gostermeye devam eder.
//
// Pointer uzerinden yazmak ORIJINALI degistirir, cunku adres orijinalin kendisini
// gosterir. Kopya ise ayri bir bellek blogudur; kopyada yapilan degisiklik
// orijinale ulasmaz. Asagidaki demo uc durumu yan yana gosterir.

namespace bolum4
{
    void demo()
    {
        cout << "[4] Yonlendirmek ve yazmak\n";
        Ogrenci ogrenci1 = { 101, "Ali Kaya", 85.5 };
        Ogrenci ogrenci2 = { 102, "Melih Kaya", 81.9 };

        Ogrenci* ptr = &ogrenci1;
        cout << "  ptr -> " << ptr->isim << " (no " << ptr->ogrenciNo
             << ", not " << ptr->notOrtalama << ")\n";

        ptr = &ogrenci2;                      // yonlendirme: nesneler degismedi
        cout << "  ptr -> " << ptr->isim << " (no " << ptr->ogrenciNo
             << ", not " << ptr->notOrtalama << ")\n";

        ptr->notOrtalama = 90.0;              // pointer uzerinden yazma
        cout << "  ogrenci2.notOrtalama = " << ogrenci2.notOrtalama
             << " (degisti)\n";
        cout << "  ogrenci1.notOrtalama = " << ogrenci1.notOrtalama
             << " (ptr artik onu gostermiyor, dokunulmadi)\n";

        Ogrenci kopya = ogrenci2;             // KOPYA: ayri bellek blogu
        kopya.notOrtalama = 10.0;
        cout << "  kopya.notOrtalama    = " << kopya.notOrtalama
             << ", ogrenci2.notOrtalama = " << ogrenci2.notOrtalama
             << " (kopya orijinali etkilemedi)\n";
    }
}

// ---------------------------------------------------------------------------
// 5. FONKSIYONA GONDERMEK: KOPYA, REFERANS, POINTER                   [CEKIRDEK]
// ---------------------------------------------------------------------------
// Bir struct'i fonksiyona gondermenin uc yolu var. Hepsi ayni ise yarar, farklari
// ne kopyalandigi ve cagri yerinde ne gorundugudur:
//
//   void f(Ogrenci ogr)    KOPYA: tum uyeler kopyalanir, fonksiyon kopya ustunde
//                          calisir. Orijinal degismez. Buyuk struct'ta pahali.
//   void f(Ogrenci& ogr)   REFERANS: kopya yok, ogr orijinalin ikinci adidir.
//                          Cagri: f(o)   -> cagri yerinde degisebilecegi gorunmez.
//   void f(Ogrenci* ogr)   POINTER: kopya yok, yalnizca adres gecer.
//                          Cagri: f(&o)  -> '&' "buradan bir adres veriyorum,
//                          degisebilir" isaretidir. Pointer bos olabilir (nullptr),
//                          bu yuzden fonksiyon baslarken kontrol etmelidir.
//
// Sadece OKUYACAKSAN, degistirmemeyi derleyiciye garanti ettir: 'const Ogrenci*'
// (veya 'const Ogrenci&'). Fonksiyon yine de yazmaya kalkarsa derleme durur:
//   void durumYazdir(const Ogrenci* ogr) { ogr->ogrenciNo = 5; }
//   HATA (g++): assignment of member 'Ogrenci::ogrenciNo' in read-only object
//
// Cagri yerinde bicim hatasi yaparsan derleyici yakalar:
//   notuArttirPointer(o, 10);          // '&' unutuldu
//   HATA (g++): cannot convert 'Ogrenci' to 'Ogrenci*'
//   notuArttirReferans(&o, 10);        // fazladan '&'
//   HATA (g++): invalid initialization of non-const reference of type 'Ogrenci&'
//               from an rvalue of type 'Ogrenci*'
//
// Hangisi ne zaman:
//   - Degistirmeyecek, nesne her zaman var       -> const referans (const Ogrenci&)
//   - Degistirecek, nesne her zaman var          -> referans (Ogrenci&)
//   - Nesne olmayabilir (arama, istege bagli)    -> pointer + nullptr kontrolu
//   - Kucuk, ucuz tip (int, double)              -> kopya (kopyalamak ucuz)
// Paralel (C#): struct'in kopya gonderilmesi C#'taki value type davranisinin
// aynisidir; referans parametresi C#'taki 'ref' parametresine benzer.

namespace bolum5
{
    void notuArttirKopya(Ogrenci ogr, double miktar)
    {
        ogr.notOrtalama += miktar;                 // kopya degisir, orijinal degismez
    }

    void notuArttirReferans(Ogrenci& ogr, double miktar)
    {
        ogr.notOrtalama += miktar;                 // orijinal degisir
    }

    void notuArttirPointer(Ogrenci* ogr, double miktar)
    {
        if (ogr == nullptr)                        // bos pointer'a dokunma
        {
            return;
        }
        ogr->notOrtalama += miktar;                // orijinal degisir
    }

    void durumYazdir(const Ogrenci* ogr)           // yalnizca okur
    {
        if (!ogr)
        {
            cout << "  (bos pointer, yazilacak ogrenci yok)\n";
            return;
        }
        cout << "  " << ogr->isim << ": " << ogr->notOrtalama
             << (ogr->notOrtalama < 50 ? " sinifta kaldi" : " sinifi gecti") << '\n';
    }

    void demo()
    {
        cout << "[5] Fonksiyona gondermek\n";
        Ogrenci ogrenci1 = { 101, "Ali Kaya", 45.0 };
        cout << "  baslangic         : " << ogrenci1.notOrtalama << '\n';

        notuArttirKopya(ogrenci1, 10);
        cout << "  kopya ile +10     : " << ogrenci1.notOrtalama << " (degismedi)\n";

        notuArttirReferans(ogrenci1, 10);
        cout << "  referans ile +10  : " << ogrenci1.notOrtalama << '\n';

        notuArttirPointer(&ogrenci1, 10);
        cout << "  pointer ile +10   : " << ogrenci1.notOrtalama << '\n';

        notuArttirPointer(nullptr, 10);
        cout << "  nullptr ile +10   : cokme yok, fonksiyon sessizce cikti\n";

        durumYazdir(&ogrenci1);
        durumYazdir(nullptr);
    }
}

// ---------------------------------------------------------------------------
// 6. NULLPTR VE GECERSIZ (DANGLING) POINTER                           [CEKIRDEK]
// ---------------------------------------------------------------------------
// Bir pointer'in uc durumu vardir:
//   gecerli : yasayan bir nesneyi gosterir.
//   bos     : nullptr, "hicbir sey gostermiyorum". Kontrol edilebilir: if (p).
//   cope    : eskiden yasayan, artik olmus bir nesneyi gosterir (dangling).
//
// nullptr, "hicbir seyi gostermiyorum" demenin acik yoludur. Gercek kullanimi: "bulunamadi".
// Asagidaki ogrenciBul dizinin KENDI elemaninin adresini doner; yoksa nullptr.
// Cagiran, pointer'i kullanmadan once kontrol etmek zorundadir.
//
// Bos pointer'i kullanmak (dereference) tanimsiz davranistir (undefined behavior):
//   Ogrenci* yok = nullptr;
//   cout << yok->isim;           // gosterilen yer yok; program genellikle coker
// Derleyici bunu yakalamaz, cokme calisma aninda olur. Savunma: kullanmadan once
// 'if (p)'.
//
// Cope pointer, yerel nesnenin adresini fonksiyondan disari tasimaktan dogar:
//   Ogrenci* yanlis()
//   {
//       Ogrenci yerel = { 1, "Gecici", 0.0 };
//       return &yerel;            // yerel, fonksiyon bitince yok olur
//   }
//   UYARI (g++): address of local variable 'yerel' returned [-Wreturn-local-addr]
//   (MSVC'de ayni durum C4172 uyarisini verir.)
// Donen adres artik yasamayan bir stack alanini gosterir; onu kullanmak tanimsiz
// davranistir. Kural: bir pointer, gosterdigi nesneden uzun yasayamaz. Bir fonksiyonun
// geri verdigi pointer, fonksiyon bittikten sonra da yasayan bir nesneyi (dizinin
// elemani, cagiranin nesnesi) gostermelidir.

namespace bolum6
{
    Ogrenci* ogrenciBul(Ogrenci dizi[], int adet, int aranan)
    {
        for (int i = 0; i < adet; ++i)
        {
            if (dizi[i].ogrenciNo == aranan)
            {
                return &dizi[i];    // dizinin kendi elemani: fonksiyon bitse de yasar
            }
        }
        return nullptr;             // bulunamadi
    }

    void demo()
    {
        cout << "[6] nullptr ve gecersiz pointer\n";
        Ogrenci liste[3] =
        {
            { 101, "Ali Kaya",    85.5 },
            { 102, "Melih Kaya",  81.9 },
            { 103, "Elif Demir",  45.0 }
        };

        Ogrenci* bulunan = ogrenciBul(liste, 3, 102);
        if (bulunan)
        {
            cout << "  bulundu: " << bulunan->isim << '\n';
            bulunan->notOrtalama = 95.0;       // dizinin kendi elemanini degistirir
            cout << "  liste[1].notOrtalama = " << liste[1].notOrtalama << '\n';
        }

        Ogrenci* yok = ogrenciBul(liste, 3, 999);
        if (yok == nullptr)
        {
            cout << "  999 numarali ogrenci bulunamadi, pointer bos, kullanilmadi\n";
        }
    }
}

// ---------------------------------------------------------------------------
// 7. '->' ASLINDA "ADRES + OFSET"                                         [ANLA]
// ---------------------------------------------------------------------------
// Struct'in uyeleri, struct blogunun icinde derleme aninda bilinen sabit konumlardadir
// (ofset: blogun basindan kac bayt ileride). p->y yazinca derleyici, calisma aninda
// arama yapmaz: "p'nin tuttugu adres + y'nin ofseti" adresindeki int'i okur.
//
//   Nokta n:   adres(n)   adres(n)+4
//              +---------+---------+
//              |   x     |   y     |        offsetof(Nokta, y) = 4  (int 4 bayt)
//              +---------+---------+
//
// Bu yuzden uye erisimi hizlidir ve nesne bellegi tek parca bir bloktur. MATLAB'in
// struct'inda alan adlari calisma aninda cozulur ve alan sonradan eklenebilir; C++'ta
// uye adi derleme aninda bir sayiya (ofsete) cevrilir ve uye listesi sabittir.

struct Nokta
{
    int x;
    int y;
};

namespace bolum7
{
    void demo()
    {
        cout << "[7] -> = adres + ofset\n";
        Nokta n = { 10, 20 };
        Nokta* p = &n;

        const char* taban  = reinterpret_cast<const char*>(p);
        const char* yAdresi = reinterpret_cast<const char*>(&p->y);

        cout << "  p->y                   = " << p->y << '\n';
        cout << "  offsetof(Nokta, y)     = " << offsetof(Nokta, y) << '\n';
        cout << "  (&p->y) - p (bayt)     = " << (yAdresi - taban)
             << "   (ofsetle ayni)\n";
    }
}

// ---------------------------------------------------------------------------
// 8. POINTER VE REFERANS: KARSILASTIRMA, CONST YERI                    [REFERANS]
// ---------------------------------------------------------------------------
// !! Bu bolum ezber icin degil, bir tasarim karari verirken veya const yazarken
//    bakmak icin. Akilda kalmasi gereken tek sey: "nesne her zaman varsa referans,
//    olmayabilirse veya baska nesneye yonlenecekse pointer"; ve const '*'in
//    SOLUNDAYSA nesne sabittir, SAGINDAYSA pointer sabittir.
//
//                          referans (Ogrenci&)     pointer (Ogrenci*)
//   bos olabilir mi        hayir                   evet (nullptr)
//   baska nesneye baglanir hayir (hep ayni nesne)  evet (p = &baska)
//   ilk deger zorunlu mu   evet                    teknik olarak hayir, ama verilmeli
//   uye erisimi            ogr.uye                 p->uye
//   cagri yeri             f(o)                    f(&o)
//   sizeof(degisken)       nesnenin boyutu         adres boyutu (x64'te 8)
//
// const'un yeri:
//   const Ogrenci* p1   p1 uzerinden nesne DEGISTIRILEMEZ; p1 baska yeri gosterebilir.
//   Ogrenci* const p2   p2 baska yeri GOSTEREMEZ; gosterdigi nesne degistirilebilir.
//   Okuma yonu: '*'dan saga ve sola dogru: "p1, const Ogrenci'ye pointer";
//   "p2, Ogrenci'ye const pointer".
//
//   const Ogrenci* p1 = &a;   p1->ogrenciNo = 5;
//   HATA (g++): assignment of member 'Ogrenci::ogrenciNo' in read-only object
//   Ogrenci* const p2 = &a;   p2 = &b;
//   HATA (g++): assignment of read-only variable 'p2'

namespace bolum8
{
    void demo()
    {
        cout << "[8] const'un yeri\n";
        Ogrenci a = { 1, "A", 50.0 };
        Ogrenci b = { 2, "B", 60.0 };

        const Ogrenci* p1 = &a;     // nesne sabit, pointer yonlendirilebilir
        p1 = &b;                    // gecerli
        // p1->ogrenciNo = 5;       // HATA (yukaridaki tanima bak)

        Ogrenci* const p2 = &a;     // pointer sabit, nesne degistirilebilir
        p2->ogrenciNo = 5;          // gecerli
        // p2 = &b;                 // HATA (yukaridaki tanima bak)

        cout << "  p1 simdi b'yi gosteriyor: " << p1->isim << '\n';
        cout << "  a.ogrenciNo p2 ile degistirildi: " << a.ogrenciNo << '\n';
    }
}

// ---------------------------------------------------------------------------
// main: tum bolumlerin demolarini sirayla calistirir
// ---------------------------------------------------------------------------
int main()
{
    bolum1::demo();
    bolum2::demo();
    bolum3::demo();
    bolum4::demo();
    bolum5::demo();
    bolum6::demo();
    bolum7::demo();
    bolum8::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra pointer.cpp -o program
