#include <iostream>
using namespace std;

// =====================================================================
// 0. HARITA
// =====================================================================
// Bu dosya: bir fonksiyonun pointer dondurmesi. new/delete 03'te,
// bellek hatalarinin tamami 05'te, stack frame'in ic yapisi 06'da.
//
// Bolumler:
//   1. int* donus turu: disari bir ADRES cikar           [CEKIRDEK]
//   2. Neden heap sart? Otel odasi checkout'ta bosalir   [CEKIRDEK]
//   3. Klasik tuzak: return &yerel                       [CEKIRDEK]
//   4. Ownership: new fonksiyonda, delete cagiranda      [CEKIRDEK]
//   5. return b / return *b / void: hangisi leak?        [CEKIRDEK]
//   6. Hocanin ara versiyonu: return'den once p = NULL   [ANLA]
//   7. Donen pointer'i kontrol etmek                     [CEKIRDEK]
//   8. Ne zaman pointer dondurmeli?                      [ANLA]
//
// Okuma rotasi:
//   1. gecis: 1 -> 2 -> 3 -> 4 -> 5 -> 7
//   2. gecis: 6 -> 8
//
// Her seyi unutursan bu uc cumle kalsin:
//   - Disari verilen adres, fonksiyondan UZUN yasayan bir kutuyu
//     gostermeli: heap (new). Yerel degiskenin adresi asla.
//   - Bir new kutusunun adresi HER AN bir yerde tutulmali; son kopya
//     kaybolursa leak.
//   - Anahtari alan depoyu bosaltir: donen pointer'i cagiran delete eder.
//
// Ders notu -> bu dosya:
//   lesson-16-.../03_functionsReturnPointers.cpp -> 1, 4, 6, 7

// =====================================================================
// 1. INT* DONUS TURU: DISARI BIR ADRES CIKAR  [CEKIRDEK]
// =====================================================================
//   int* fonksiyon() { ... return p; }
//
// Donus turu int*: fonksiyon disari bir ADRES verir. Her return gibi
// deger KOPYALANARAK cikar; kopyalanan sey 8 baytlik bir adres.
// Cagiran taraf onu kendi pointer'ina yazar:
//   int* ptr = fonksiyon();
// Mantik 01'deki parametre kopyasinin tersi: orada adres iceri girdi,
// burada disari cikiyor.

// =====================================================================
// 2. NEDEN HEAP SART?  [CEKIRDEK]
// =====================================================================
// Fonksiyonun yerel degiskenleri OTEL ODASIDIR: fonksiyon bitince
// (checkout) oda bosaltilir. new kutusu KIRALIK DEPODUR: delete gelene
// kadar durur. Adres = anahtar.
//
// Disari bir anahtar veriyorsan, o anahtarin actigi yer fonksiyon
// bittikten sonra da var olmali. Odanin anahtarini verirsen, misafir
// geldiginde oda baskasina verilmis olur.

namespace dogru {
    int* fonksiyon()
    {
        int* p = new int;   // p: stack'te, 8 baytlık bir kutu (fonksiyonun frame'inde)
                    // new int: heap'te, 4 baytlık bir kutu
                    // p'nin İÇİNDEKİ değer = heap kutusunun adresi
        *p = 37;    // heap kutusuna 37 yazıldı
        return p;   // p'nin içindeki ADRES kopyalanıp dışarı verildi
}                   // frame kalktı: p kutusu yok oldu
                    // heap kutusu (37) yaşamaya devam ediyor

    void demo()
    {
        cout << "--- 2. Heap ile dogru versiyon ---" << endl;
        int* ptr = fonksiyon();
        if (ptr != nullptr)
        {
            cout << "  *ptr = " << *ptr << endl;
        }
        delete ptr;             // anahtari alan iade eder
        ptr = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 3. KLASIK TUZAK: RETURN &YEREL  [CEKIRDEK]
// =====================================================================
//   int* yanlis() {
//       int x = 37;     // x bu fonksiyonun stack frame'inde
//       return &x;      // frame kalkinca x olur
//   }
//   int* p = yanlis();  // p DANGLING: olmus bir kutunun adresi
//   // cout << *p;      UB: bazen 37, bazen cop, bazen cokme
//
// UYARI (g++): address of local variable 'x' returned [-Wreturn-local-addr]
// MSVC: C4172 (returning address of local variable or temporary).
// Bu bir HATA degil, UYARI: kod derlenir. Uyariyi hata gibi oku.
//
// Tehlikesi: hemen ardindan *p okursan cogu zaman 37 GORURSUN (kutu
// henuz uzerine yazilmadi). "Calisiyor" sanirsin. Sonraki ilk fonksiyon
// cagrisi ayni stack yerini kullanir ve degeri ezer.
//
// Duzeltme secenekleri:
//   - Degeri dondur: int dogru() { int x = 37; return x; }  (en basiti)
//   - Gercekten adres lazimsa heap: bolum 2.

// =====================================================================
// 4. OWNERSHIP: NEW FONKSIYONDA, DELETE CAGIRANDA  [CEKIRDEK]
// =====================================================================
// new ile delete ayni fonksiyonda olmak zorunda degil. Kural:
//   "Bir new -> bir delete, nerede olursa olsun."
// Heap pointer'ini ALAN taraf, onu iade etmekle SORUMLU olur.
// Buna ownership (sahiplik) denir: "anahtari alan depoyu bosaltir."
//
//   fonksiyon(): new  -> anahtar uretildi
//   return p         -> anahtar main'e devredildi
//   main: delete ptr  -> anahtari alan iade etti
//
// Fonksiyonun adi ve belgesi bunu soylemeli; ham pointer'da bu soz
// sadece senin disiplinine bagli. (Modern cozum: unique_ptr donmek;
// sahipligi tur kendisi tasir. Checkpoint 5.)

// =====================================================================
// 5. RETURN B / RETURN *B / VOID: HANGISI LEAK?  [CEKIRDEK]
// =====================================================================
// Senin sordugun iki yan soru (video 81 sonrasi) bu bolumu dogurdu.
//
// TAKILDIGIN YER 1: "f void, b'yi nasil dondurecek?"
//   void f() { int a = 5; int* b = new int(7); }
//   Dondurmuyor. } gelince 5 olur, 7 heap'te kalir, ama TEK anahtar b
//   de olur. 7'ye artik ulasilamaz: MEMORY LEAK. Adresin donmesi
//   gerekmesinin sebebi tam olarak bu.
//
// TAKILDIGIN YER 2: "b yerine *b dondursem?"
//   int f() { int* b = new int(7); return *b; }
//   Donus turu int olur; cagiran 7'nin KOPYASINI alir, depoyu degil.
//   Heap kutusunun anahtari kaybolur: yine leak. Deger donduruyorsan new
//   anlamsizdi: int a = 7; return a; ayni isi temiz yapar.
//
//   versiyon      cagiranin eline gecen       sonuc
//   return b      anahtar (adres)             DOGRU, cagiran delete eder
//   return *b     7'nin kopyasi               LEAK (anahtar kayboldu)
//   void          hicbir sey                  LEAK (anahtar kayboldu)
//
// Kural: bir new kutusunun adresi her an EN AZ BIR yerde tutulmali.

namespace uculu {
    int* anahtarVer()
    {
        int* b = new int(7);
        return b;
    }

    int degerVer()
    {
        int a = 7;              // new gereksiz: deger donecekse stack yeter
        return a;
    }

    void demo()
    {
        cout << "--- 5. return b vs deger ---" << endl;
        int* p = anahtarVer();
        cout << "  anahtarVer -> *p = " << *p << " (cagiran delete edecek)" << endl;
        delete p;
        p = nullptr;
        int d = degerVer();
        cout << "  degerVer   -> " << d << " (heap yok, leak yok)" << endl;
        cout << endl;
    }
}

// =====================================================================
// 6. HOCANIN ARA VERSIYONU: RETURN'DEN ONCE p = NULL  [ANLA]
// =====================================================================
// Video 81'de hoca once su hali gosterdi:
//   int* fonksiyon() {
//       int* p = new int;
//       *p = 37;
//       p = NULL;        // !!
//       return p;
//   }
// Iki sonuc birden:
//   1. Fonksiyon NULL dondurur; main'deki if (ptr != NULL) basmayi atlar.
//   2. Heap kutusu LEAK olur: tek adresi NULL ile ezildi.
// Ders: donen pointer'lar neden NULL'a karsi kontrol edilir, ve leak'in
// "adresin son kopyasini kaybetmek" oldugunun canli ornegi.

// =====================================================================
// 7. DONEN POINTER'I KONTROL ETMEK  [CEKIRDEK]
// =====================================================================
// Pointer donduren bir fonksiyon "bulamadim / olusturamadim" demek icin
// nullptr dondurebilir. Cagiran her zaman kontrol eder:
//   int* p = bul(...);
//   if (p != nullptr) { *p ... }
// Pointer'i reference'tan ayiran ozelliklerden biri bu: reference
// "hicbir sey" olamaz, pointer olabilir (01, bolum 10).

namespace arama {
    int* bul(int* dizi, int n, int aranan)
    {
        for (int i = 0; i < n; i++)
        {
            if (dizi[i] == aranan)
            {
                return dizi + i;   // dizinin ICINDE bir adres: cagiran yasatir
            }
        }
        return nullptr;            // bulunamadi
    }

    void demo()
    {
        cout << "--- 7. nullptr donen fonksiyon ---" << endl;
        int arr[4] = { 3, 8, 12, 20 };
        int* p = bul(arr, 4, 12);
        if (p != nullptr)
        {
            *p = 99;               // orijinal dizideki eleman degisti
        }
        int* q = bul(arr, 4, 7);
        cout << "  arr[2] = " << arr[2] << ", 7 bulundu mu? " << (q != nullptr ? "evet" : "hayir") << endl;
        // Burada delete YOK: adresler main'in stack dizisinden geliyor.
        cout << endl;
    }
}

// =====================================================================
// 8. NE ZAMAN POINTER DONDURMELI?  [ANLA]
// =====================================================================
// Bolum 7'deki bul() ornegi onemli bir ayrimi gosteriyor: donen adres
// HEAP'ten gelmek zorunda degil. Sart sadece sunu: gosterdigi kutu
// fonksiyondan uzun yasamali. bul() main'in dizisinin icini gosterdi;
// o dizi main'de yasiyor, sorun yok. Yasak olan sadece fonksiyonun
// KENDI yerelinin adresi.
//
// Karar sirasi (modern C++):
//   - Sadece bir deger lazim       -> deger dondur (int).
//   - Var olan bir seyi gosterecek -> pointer ya da reference; olmayabilirse
//                                     pointer + nullptr.
//   - Yeni nesne uretip devredecek -> ham new + return ogrenmek icin;
//                                     gercek kodda unique_ptr (Checkpoint 5).

int main()
{
    dogru::demo();
    uculu::demo();
    arama::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra 04_returning_pointers.cpp -o program
