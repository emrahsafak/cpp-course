#include <iostream>
using namespace std;

// =====================================================================
// 0. HARITA
// =====================================================================
// Bu dosya: new, delete, nullptr ve dinamik diziler. Pointer temeli 01'de,
// fonksiyondan pointer dondurmek 04'te, bellek hatalari 05'te, stack ve
// heap'in ic yapisi 06'da.
//
// Bolumler:
//   1. Iki cesit kutu: otel odasi vs depo                  [CEKIRDEK]
//   2. new: heap'ten isimsiz bir kutu                       [CEKIRDEK]
//   3. new int / new int(5) / new int[n] / new int[n]()     [CEKIRDEK]
//   4. delete: kutuyu iade et, anahtari degil               [CEKIRDEK]
//   5. nullptr ve NULL kontrolu                             [CEKIRDEK]
//   6. Pointer'i tekrar kullanmak                           [CEKIRDEK]
//   7. Kurallar: ne delete edilir, ne edilmez               [CEKIRDEK]
//   8. Dinamik dizi: new int[n] ve delete[]                 [CEKIRDEK]
//   9. Neden int arr[n] olmaz?                              [ANLA]
//  10. Senin deneyin: adresler ve yeniden kullanilan blok   [ANLA]
//
// Okuma rotasi:
//   1. gecis: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8
//   2. gecis: 9 -> 10
//
// Her seyi unutursan bu uc cumle kalsin:
//   - new kutuyu heap'te acar ve ADRESINI verir; o adresi kaybetme.
//   - delete kutuyu iade eder, pointer'a dokunmaz: hemen p = nullptr.
//   - new -> delete, new[] -> delete[]; her biri TAM BIR kez.
//
// Ders notu -> bu dosya:
//   lesson-16-.../01_new&Delete.cpp     -> 2, 4, 5, 6
//   lesson-16-.../02_nullPointers.cpp   -> 3, 5
//   lesson-16-.../04_dynamicArray.cpp   -> 8, 9

// =====================================================================
// 1. IKI CESIT KUTU: OTEL ODASI VS DEPO  [CEKIRDEK]
// =====================================================================
// TAKILDIGIN YER: video 81'de stack frame + heap + dangling + ownership
//   tek bir cevapta geldi: "anlamadim". Cok fazla sey bir anda.
// OTURTAN: TEK fikir. Iki cesit kutu var:
//
//   int x = 5;          OTEL ODASI. Cikista (fonksiyon bitince)
//                       otomatik bosaltilir. (STACK)
//   new int(5)          KIRALIK DEPO. Sen iptal edene (delete) kadar
//                       durur. (HEAP)
//   adres               DEPONUN ANAHTARI. Pointer'da tutulur.
//
// Hepsi bu. Bu dosyanin geri kalani bu benzetmenin detayi.

// =====================================================================
// 2. NEW: HEAP'TEN ISIMSIZ BIR KUTU  [CEKIRDEK]
// =====================================================================
//   int* p = new int;
//
// Bu satir IKI kutu acar:
//   p      : STACK'te, 8 bayt, adres tutar. Adi var.
//   new int: HEAP'te, 4 bayt. ADI YOK, sadece adresi var.
// new heap'ten bir kutu ister ve adresini DONDURUR; = ile p'ye yazilir.
//
//   STACK                  HEAP
//   [ p : 5000 ] ------>   [ ? ]  @5000
//
// Heap kutusuna ancak adresi uzerinden ulasilir: *p.
// (Heap manager'in nasil yer buldugu: 06.)

// =====================================================================
// 3. NEW INT / NEW INT(5) / NEW INT[N] / NEW INT[N]()  [CEKIRDEK]
// =====================================================================
//   yazim           ne acar               ici
//   new int         tek int               BASLATILMAZ (cop; VS Debug: CD)
//   new int(5)      tek int               5
//   new int[n]      n elemanli dizi       BASLATILMAZ (VS Debug: CDCDCDCD)
//   new int[n]()    n elemanli dizi       hepsi 0
//
// Parantez ile koseli parantez cok farkli:
//   new int(5)   -> TEK int, degeri 5
//   new int[5]   -> 5 ELEMANLI dizi, degerleri belirsiz
//
// HEAP_LAB deneyi: ayni Debug ortaminda new int[3] -> CDCDCDCD
// (-842150451), new int[3]() -> 0 0 0. Fark sadece sondaki ().

namespace yazimlar {
    void demo()
    {
        cout << "--- 3. new yazimlari ---" << endl;
        int* a = new int(5);
        int* b = new int[3]();
        cout << "  new int(5)  -> " << *a << endl;
        cout << "  new int[3]()-> " << b[0] << " " << b[1] << " " << b[2] << endl;
        delete a;
        delete[] b;
        a = nullptr;
        b = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 4. DELETE: KUTUYU IADE ET, ANAHTARI DEGIL  [CEKIRDEK]
// =====================================================================
//   delete p;
//
// - HEAP'teki kutu sisteme iade edilir. Yer baskasina verilebilir.
// - p'ye DOKUNULMAZ. p hala stack'te ve hala eski adresi tutar.
//   Buna DANGLING POINTER denir ("sallanan": bagli oldugu yer artik yok).
// - "delete adresi siler" YANLIS. Ne adres silinir ne p.
//
//   delete p   -> depoyu iade et
//   p = nullptr-> anahtarin uzerine "gecersiz" yaz
//   }          -> anahtarligin kendisi (p) gider (06)
//
// p = nullptr HICBIR bellegi iade etmez; sadece p'nin icine 0 yazar.
// Amaci: "bu anahtar gecerli mi?" sorusunu cevaplanabilir yapmak.

// =====================================================================
// 5. NULLPTR VE NULL KONTROLU  [CEKIRDEK]
// =====================================================================
//   if (p != nullptr) { *p ... }
// Dereference'tan once "p bir yeri gosteriyor mu?" diye sor.
//
// Video 80 kalibi: "p bossa, kullanmadan once ona gecerli bir kutu ver":
//   int* p = nullptr;
//   if (p != nullptr) *p = 5;
//   else              p = new int(5);
//
// NULL: C'den kalma makro, aslinda 0. nullptr: modern C++, tur guvenli.
// Hoca NULL kullaniyor; ikisi de calisir, yeni kodda nullptr yaz.
// delete nullptr guvenlidir: hicbir sey yapmaz.

namespace kontrol {
    void demo()
    {
        cout << "--- 5. nullptr kontrolu ---" << endl;
        int* p = nullptr;
        if (p != nullptr)
        {
            *p = 5;
        }
        else
        {
            p = new int(5);
        }
        cout << "  *p = " << *p << endl;
        delete p;
        p = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 6. POINTER'I TEKRAR KULLANMAK  [CEKIRDEK]
// =====================================================================
// TAKILDIGIN YER: "delete'ten sonra p'ye tekrar adres vermek icin new mi
//   kullanmam lazim?"
// OTURTAN: HAYIR. Herhangi bir gecerli adres olur:
//   p = &x;        stack'teki bir degisken
//   p = arr;       bir dizi
//   p = new int;   YENI bir heap kutusu (sadece yeni kutu gerekiyorsa)
// new sadece yeni bir kutu lazim oldugunda.
//
// Ders notu 01_new&Delete akisi:
//   p = new int; *p = 5;  delete p; p = NULL;
//   p = new int; *p = 10; delete p;           -> 5 / 10

namespace tekrar {
    void demo()
    {
        cout << "--- 6. Pointer'i tekrar kullanmak ---" << endl;
        int x = 7;
        int* p = new int(5);
        cout << "  heap  : " << *p << endl;
        delete p;
        p = &x;                       // new gerekmedi
        cout << "  stack : " << *p << endl;
        p = new int(10);              // yeni kutu gerekti
        cout << "  heap  : " << *p << endl;
        delete p;
        p = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 7. KURALLAR: NE DELETE EDILIR, NE EDILMEZ  [CEKIRDEK]
// =====================================================================
// 1. Her new -> tam olarak BIR delete. Eksik = leak, fazla = double
//    delete (05).
// 2. new -> delete, new[] -> delete[]. Karistirmak UB.
// 3. new'den GELMEYEN adres asla delete edilmez:
//      int x = 5; int* p = &x;
//      // delete p;
//      // UYARI (g++): 'void operator delete(void*, long unsigned int)'
//      //              called on unallocated object 'x' [-Wfree-nonheap-object]
//    x stack'te; onu } temizler. VS Debug'da calistirirsan coker.
// 4. delete'ten sonra p = nullptr.
// 5. delete'ten sonra *p kullanma (use-after-free, 05).
//
// Ownership (sahiplik): bir heap kutusunu kim delete edecek? "Anahtari
// alan depoyu bosaltir." Fonksiyonlar arasi devri 04'te.

// =====================================================================
// 8. DINAMIK DIZI: NEW INT[N] VE DELETE[]  [CEKIRDEK]
// =====================================================================
// Boyut calisma aninda belli oldugunda (kullanicidan n):
//   int* p = new int[n];
//   p[i] / *(p + i)   normal dizi gibi kullanilir (02)
//   delete[] p;       tum diziyi iade et
//
// Dikkat edilecekler:
// - new int[n] baslatilmaz; okumadan once yaz ya da new int[n]() kullan.
// - p sadece ILK elemanin adresini tutar; dizinin boyutunu BILMEZ.
//   n'yi ayrica sakla. sizeof(p) = 8, eleman sayisi degil.
// - Dongu sinirlari: i < n. i <= n son elemandan sonrasina tasar (05).
// - delete p (koseli parantezsiz) YANLIS: new[] ile alinan delete[] ile
//   iade edilir.
//
// Modern C++: ayni isi vector<int> v(n); yapar ve delete'i kendisi yapar
// (06, 10. bolum). Ham new[]'i anlamak icin ogreniyoruz.

namespace dinamik {
    void demo()
    {
        cout << "--- 8. Dinamik dizi ---" << endl;
        int n = 4;                    // gercekte cin >> n
        int* p = new int[n];
        for (int i = 0; i < n; i++)
        {
            p[i] = i + 1;
        }
        int toplam = 0;
        for (int i = 0; i < n; i++)
        {
            toplam += p[i];
        }
        cout << "  toplam = " << toplam << ", sizeof(p) = " << sizeof(p) << " (boyutu bilmez)" << endl;
        delete[] p;
        p = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 9. NEDEN INT ARR[N] OLMAZ?  [ANLA]
// =====================================================================
//   int n; cin >> n;
//   // int arr[n];
// Stack frame'in boyutu COMPILE TIME'da sabitlenir: derleyici "bu
// fonksiyona kac bayt stack lazim" hesabini program calismadan yapar.
// n ise RUN TIME'da belli olur. Derleyici bilmedigi bir boyutu plana
// koyamaz.
// - Visual Studio: derleme hatasi (sabit ifade bekler).
// - g++: kendi eklentisiyle kabul eder (VLA). Standart disi:
//   UYARI (g++ -pedantic): ISO C++ forbids variable length array 'arr' [-Wvla]
// Sonuc: boyut calisma aninda belliyse heap (new int[n]) ya da vector.

// =====================================================================
// 10. SENIN DENEYIN: ADRESLER VE YENIDEN KULLANILAN BLOK  [ANLA]
// =====================================================================
// Kendi pratik kodunda (video 79) &x, &p ve p'yi yan yana bastin:
// - &x ile &p birbirine cok yakin cikti (ikisi de stack).
// - new'den sonra p bambaska bir bolgedeydi (heap).
// - delete + yeni bir new int: AYNI heap adresi geri geldi. Iade edilen
//   blok tekrar kullanildi. Use-after-free'nin neden baskasinin verisini
//   bozabildiginin sebebi bu (05).
// - Kodun new ile bitiyordu, delete yoktu: LEAK. Program kapaninca
//   isletim sistemi geri alir; oyun dongusunde birikir.

namespace deney {
    void demo()
    {
        cout << "--- 10. Adres deneyi ---" << endl;
        int x = 1;
        int* p = new int(2);
        cout << "  &x (stack) = " << &x << endl;
        cout << "  &p (stack) = " << &p << endl;
        cout << "  p  (heap)  = " << p << endl;
        int* eski = p;
        delete p;
        p = new int(3);
        cout << "  yeni new   = " << p << (p == eski ? "  (ayni blok tekrar verildi)" : "  (farkli blok)") << endl;
        delete p;
        p = nullptr;
        cout << endl;
    }
}

int main()
{
    yazimlar::demo();
    kontrol::demo();
    tekrar::demo();
    dinamik::demo();
    deney::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra 03_new_delete_null.cpp -o program
