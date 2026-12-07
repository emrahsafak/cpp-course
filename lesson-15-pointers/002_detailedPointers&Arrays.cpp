#include <iostream>
using namespace std;

// =====================================================================
// 0. HARITA
// =====================================================================
// Bu dosya: diziler ve pointer'lar. Temel (bayt, adres, p / *p) 01'de.
// Dinamik diziler (new int[n]) 03'te.
//
// Bolumler:
//   1. Dizi = yan yana kutular                              [CEKIRDEK]
//   2. Array decay: dizinin adi adrese donusur              [CEKIRDEK]
//   3. arr ile p ayni sey degil                             [ANLA]
//   4. Pointer arithmetic: +1 = bir sonraki ELEMAN          [CEKIRDEK]
//   5. arr[i] == *(arr + i)                                 [CEKIRDEK]
//   6. Uclu: p + 2 / *(p + 2) / *p + 2                       [CEKIRDEK]
//   7. Okumak vs pointer'i yurutmek: *(p + 2) vs p++        [CEKIRDEK]
//   8. Pointer ile diziyi gezmek                            [CEKIRDEK]
//   9. Dizinin disi: undefined behavior                     [CEKIRDEK]
//  10. Diziyi fonksiyona gondermek                          [CEKIRDEK]
//  11. Hocanin tablosu vs gercek bellek                     [ANLA]
//  12. Iz surme alistirmalari (sinavlar + senin hatalarin)  [CEKIRDEK]
//
// Okuma rotasi:
//   1. gecis: 1 -> 2 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> 10 -> 12
//   2. gecis: 3 -> 11
//   (Bu dosyada [REFERANS] bolum yok.)
//
// Her seyi unutursan bu uc cumle kalsin:
//   - arr yazdigin yerde ilk elemanin adresi kullanilir: int* p = arr;
//   - p + i, i ELEMAN ilerler; arr[i] ile *(arr + i) ayni seydir.
//   - Parantez once yapilir; * disinda kalani okur:
//     *(p + 2) = iki ileri git ve oku,  *p + 2 = oku ve 2 ekle.
//
// Takildiginda: diziyi {3, 40, 50} gibi birbirinden cok farkli
// sayilarla kur, adresleri ve degerleri bas. Benzer sayilar hatayi
// gizler.
//
// Ders notu -> bu dosya:
//   lesson-15-pointers/03_pointersArrays.cpp       -> 1-6, 9, 11
//   lesson-15-pointers/05_pointersExam2.cpp        -> 7, 12
//   lesson-16-.../05_pointersExam.cpp              -> 5, 12

// =====================================================================
// 1. DIZI = YAN YANA KUTULAR  [CEKIRDEK]
// =====================================================================
//   int arr[3] = { 8, 12, 20 };
//
//   adres   icerik
//   1000    8      <- arr[0]
//   1004    12     <- arr[1]
//   1008    20     <- arr[2]
//
// - 3 int, ARDISIK, toplam 12 bayt. C++ dizilerde bunu garanti eder
//   (ayri degiskenlerde etmez).
// - arr bu 12 baytlik BLOGUN tamamidir. Ayrica bir "arr kutusu" yoktur.
// - Blogun adresi = ilk elemanin adresi = 1000.

// =====================================================================
// 2. ARRAY DECAY: DIZININ ADI ADRESE DONUSUR  [CEKIRDEK]
// =====================================================================
// arr'i bir ifadede kullandigin an derleyici onu ILK ELEMANIN ADRESINE
// cevirir:
//   int* p = arr;     // aslinda: int* p = &arr[0];   -> p = 1000
//
// Calisma kurali (kod yazmaya yeter):
//   "arr yazdigin yerde ilk elemanin adresi kullanilir; bu yuzden
//    int* p = arr; p'yi ilk elemana yoneltir."
//
// Iki istisna (decay OLMAZ): sizeof(arr) ve &arr. Ikisi de diziyi
// butun olarak gorur. Bkz. 3.

// =====================================================================
// 3. ARR ILE P AYNI SEY DEGIL  [ANLA]
// =====================================================================
//                          arr (dizi)              p (pointer)
//   nedir                  12 baytlik blok         8 baytlik adres kutusu
//   sizeof                 12                      8
//   &arr / &p              1000 (dizinin adresi)   p'nin KENDI kutusu
//   baska yeri gosterir mi HAYIR                   EVET (p = &x;)
//   ++ yapilir mi          HAYIR                   EVET (p++ -> 1004)
//
// arr sabit bir blok, p uzerinde gezinen bir ok.
//
//   // arr = p;
//   // HATA (g++): incompatible types in assignment of 'int*' to 'int [3]'
//   // arr++;
//   // HATA (g++): lvalue required as increment operand
//
// SENIN DENEYIN (video 76): "12 mi 16 mi, arr'i da sayinca?" diye sordun,
// sizeof ile olctun: 12. arr ile &arr ayni adresi basti: ayri bir arr
// kutusu yok.
//
// ACIK KALAN NOKTA (bilerek sonraya birakildi):
//   "arr ilk adresi TUTAR" ile "arr kullanildiginda ilk adresi VERIR"
//   farki. Dogrusu ikincisi. Benzetme: APARTMAN (arr) bir adrese sahip
//   ama o adresi yazan bir odasi yok. KAGIT (p) bir adres saklar ve
//   silinip yeniden yazilabilir. Bu fark kod yazarken bir sey
//   degistirmez; sizeof / & / atama deneyleri kaniti.

//   EK: arr ile &arr ayni adresi verir ama farkli TIPTEDIR.
//   arr   -> int*       : +1 bir ELEMAN ilerler (4 bayt)
//   &arr  -> int(*)[3]  : +1 TUM DIZI kadar ilerler (12 bayt)
//  "Ayni adres" demek "ayni pointer" demek degildir; tip, adim
//   buyuklugunu belirler.

namespace fark {
    void demo()
    {
        cout << "--- 3. arr vs p ---" << endl;
        int arr[3] = { 8, 12, 20 };
        int* p = arr;
        cout << "  sizeof(arr) = " << sizeof(arr) << ", sizeof(p) = " << sizeof(p) << endl;
        cout << "  arr  = " << arr << endl;
        cout << "  &arr = " << &arr << "   (ayni: ayri arr kutusu yok)" << endl;
        cout << "  p    = " << p << endl;
        cout << "  &p   = " << &p << "   (p'nin kendi kutusu)" << endl;
        cout << "  arr + 1  = " << (arr + 1) << "  (bir ELEMAN ileri, +4 bayt)" << endl;
        cout << "  &arr + 1 = " << (&arr + 1) << "  (TUM DIZI ileri, +12 bayt)" << endl;
        cout << endl;
    }
}

// =====================================================================
// 4. POINTER ARITHMETIC: +1 = BIR SONRAKI ELEMAN  [CEKIRDEK]
// =====================================================================
// p + i, adrese i BAYT degil, i ELEMAN ekler:
//   p + i  ==  adres + i * sizeof(*p)
//
//   p + 0 -> 1000 -> *(p + 0) = 8
//   p + 1 -> 1004 -> *(p + 1) = 12
//   p + 2 -> 1008 -> *(p + 2) = 20
//
// int* ise 4, double* ise 8, char* ise 1 bayt ilerler. Pointer'in turunun
// varlik sebeplerinden biri bu (01, bolum 7).
// p - 1 bir eleman geri gider; dizinin icinde kaldikca guvenli.
//
// SENIN DENEYIN: arr, arr+1, arr+2 adresleri ...FB88, ...FB8C, ...FB90.
// Son hex hane 8 -> C -> 0 (+4, +4).

namespace aritmetik {
    void demo()
    {
        cout << "--- 4. Pointer arithmetic ---" << endl;
        int arr[3] = { 8, 12, 20 };
        int* p = arr;
        for (int i = 0; i < 3; i++)
        {
            cout << "  p + " << i << " = " << (p + i) << " -> " << *(p + i) << endl;
        }
        double darr[2] = { 1.5, 2.5 };
        double* dp = darr;
        cout << "  double*: dp = " << dp << ", dp + 1 = " << (dp + 1) << " (8 bayt ileri)" << endl;
        cout << endl;
    }
}

// =====================================================================
// 5. arr[i] == *(arr + i)  [CEKIRDEK]
// =====================================================================
// Koseli parantez bir kisaltmadir:
//   arr[i]  ==  *(arr + i)
//   p[i]    ==  *(p + i)
// Dizi indekslemenin kendisi pointer arithmetic'tir. Bu yuzden pointer
// uzerinde de [] calisir.
//
// DIKKAT: p[1], p'nin SU AN gosterdigi yerden sayar, dizinin basindan
// degil. p ilerlediyse p[0] artik arr[0] degildir.
//
// Sinav (video 83):
//   int a[5], *p, z;  a[i] = i * i -> {0, 1, 4, 9, 16}
//   p = a;  z = *(p + 1) + *(a + 2);   -> a[1] + a[2] = 1 + 4 = 5
// Tuzak: int a[5], *p, z;  satirinda * sadece p'ye ait; z duz int.

// =====================================================================
// 6. UCLU: p + 2 / *(p + 2) / *p + 2  [CEKIRDEK]
// =====================================================================
// (Senin ifadenle: "bura onemliydi, oturdu".)
//
//   ifade       ne yapar                       sonuc
//   p + 2       adres hesabi                   bir ADRES
//   *(p + 2)    adres hesabi, sonra oraya git  bir DEGER (arr[2])
//   *p + 2      once git, sonra deger hesabi   bir DEGER (arr[0] + 2)
//
// Hafiza kurali: parantez once yapilir; * disinda kalani okur.
// *(p)+2 ile *p + 2 ayni seydir: * toplamadan once calisir.
//
// SENIN HATAN: *arr+1 yazip arr[1] bekledin. Gercekte (*arr) + 1 =
// ilk eleman + 1. Dizin {3, 4, 5} oldugu icin ikisi de 4 cikti ve hata
// gizlendi. {3, 40, 50} ile 4 vs 40 olarak ortaya cikar.
// Dogrusu: *(arr + 1).

namespace uclu {
    void demo()
    {
        cout << "--- 6. Uclu ---" << endl;
        int arr[3] = { 3, 40, 50 };
        int* p = arr;
        cout << "  p + 2    = " << (p + 2) << "  (adres)" << endl;
        cout << "  *(p + 2) = " << *(p + 2) << "  (arr[2])" << endl;
        cout << "  *p + 2   = " << *p + 2 << "   (arr[0] + 2)" << endl;
        cout << "  *arr + 1 = " << *arr + 1 << ", *(arr + 1) = " << *(arr + 1) << endl;
        cout << endl;
    }
}

// =====================================================================
// 7. OKUMAK VS POINTER'I YURUTMEK  [CEKIRDEK]
// =====================================================================
// TAKILDIGIN YER (Sinav 7): "Pointer'in amaci kopyasiz ulasmak; neden
//   *(ptr1 + 2) sadece okuma da ptr1++ atama?"
// OTURTAN: pointer, x gibi bir DEGISKEN.
//   x + 2       gecici hesap, x degismez.
//   x++         x'e yazar, kalici.
//   Ayni sey pointer icin:
//   *(ptr1 + 2) "iki ileriye bak", ok yerinde kalir.
//   ptr1++      "oku yurut", kalici: ptr1 = ptr1 + 1.
//
// Hedefe ulasmak (*p) ile pointer'in kendisini oynatmak (p++, p = &x)
// iki ayri islemdir. p++ dizinin DEGERLERINI hic degistirmez.
// (Ilk once "ptr++ = ptr + 2" yazmistin: dogrusu + 1, yani 4 bayt.)
//
// Sinav 7 (video 78):
//   int arr[5] = {10, 20, 30, 40, 50};
//   int* ptr1 = arr;  int* ptr2 = arr + 3;     -> *ptr2 = 40
//   ptr1++;  ptr2--;                           -> *ptr1 = 20, *ptr2 = 30
//   Cikti: 40 / 20 / 30 (dogru cozdun).

namespace yurutme {
    void demo()
    {
        cout << "--- 7. Okumak vs yurutmek ---" << endl;
        int arr[5] = { 10, 20, 30, 40, 50 };
        int* ptr1 = arr;
        cout << "  *(ptr1 + 2) = " << *(ptr1 + 2) << ", ptr1 hala arr[0]'da: *ptr1 = " << *ptr1 << endl;
        ptr1++;
        cout << "  ptr1++ sonrasi *ptr1 = " << *ptr1 << " (ok kalici olarak yurudu)" << endl;
        cout << "  arr degisti mi? arr[0] = " << arr[0] << " (hayir)" << endl;
        cout << endl;
    }
}

// =====================================================================
// 8. POINTER ILE DIZIYI GEZMEK  [CEKIRDEK]
// =====================================================================
// Her turda p 4 bayt ilerler. arr ile bunu yapamazsin (arr++ yasak).
// Bitis kontrolu icin "son elemandan bir sonraki" adres kullanilabilir:
// arr + n. Bu adresi HESAPLAMAK serbest, oraya GITMEK (*) yasak.

namespace gezinti {
    void demo()
    {
        cout << "--- 8. Gezinti ---" << endl;
        int arr[3] = { 8, 12, 20 };
        cout << "  indeksle : ";
        for (int i = 0; i < 3; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl << "  pointerla: ";
        for (int* p = arr; p != arr + 3; p++)
        {
            cout << *p << " ";
        }
        cout << endl << endl;
    }
}

// =====================================================================
// 9. DIZININ DISI: UNDEFINED BEHAVIOR  [CEKIRDEK]
// =====================================================================
// Pointer arithmetic sadece BIR DIZININ ICINDE anlamlidir.
//   n elemanli dizide gecerli: arr[0] .. arr[n-1].
//   arr + n      hesaplanabilir (bitis isareti), *(arr + n) YASAK.
//   arr - 1      hesaplamak bile tanimsiz.
// Disari okumak cop/boya verir; disari YAZMAK sessizce baska bir seyi
// bozar. Derleyici durdurmaz, program genelde cokmez: en tehlikelisi bu.
// En yaygin sebep: dongude i <= n (dogrusu i < n).
//
// SENIN DENEYIN: tek bir int x icin *(p + 1) -> -858993460 (VS, 0xCC).
// Adres hesabi dogruydu; o baytlarin sahibi yoktu. Heap tarafindaki
// devami (FD nobetcileri, HEAP CORRUPTION) 05'te.
//   // int arr[3] = { 1, 2, 3 };
//   // cout << arr[3];    UB
//   // arr[3] = 99;       UB, sessiz bozulma

// =====================================================================
// 10. DIZIYI FONKSIYONA GONDERMEK  [CEKIRDEK]
// =====================================================================
// Bir diziyi fonksiyona gonderince TUM dizi kopyalanmaz; decay olur ve
// sadece ilk elemanin ADRESI (8 bayt) kopyalanir. 01'deki "adres kopyasi"
// mantiginin aynisi.
//   void f(int arr[])   ==   void f(int* arr)   (ikisi ayni sey)
// Sonuclari:
//   - Fonksiyon dizinin ORIJINALINI degistirebilir.
//   - Fonksiyon dizinin boyutunu BILEMEZ: icerde sizeof(arr) = 8.
//     Bu yuzden boyut ayrica gonderilir (int n).
//   - Degistirmeyecekse: const int* arr (01, bolum 12).

namespace fonksiyon {
    void ikiyeKatla(int* arr, int n)
    {
        for (int i = 0; i < n; i++)
        {
            arr[i] = arr[i] * 2;
        }
    }

    void yazdir(const int* arr, int n)
    {
        cout << "  ";
        for (int i = 0; i < n; i++)
        {
            cout << arr[i] << " ";
        }
        cout << "  (fonksiyon icinde sizeof(arr) = " << sizeof(arr) << ")" << endl;
    }

    void demo()
    {
        cout << "--- 10. Diziyi fonksiyona gondermek ---" << endl;
        int arr[3] = { 1, 2, 3 };
        ikiyeKatla(arr, 3);
        yazdir(arr, 3);
        cout << "  main'de sizeof(arr) = " << sizeof(arr) << endl;
        cout << endl;
    }
}

// =====================================================================
// 11. p = arr; GERCEKTE NE OLUR  [CEKIRDEK]
// =====================================================================
// int arr[3] = { 8, 12, 20 };
//
// Bellekte TEK blok var, baska hicbir sey yok:
//
//   adres   icerik
//   1000    8      <- arr[0]
//   1004    12     <- arr[1]
//   1008    20     <- arr[2]
//
// arr'in KENDI AYRI bir kutusu yoktur (p'nin aksine). arr bir ifadede
// kullanildiginda, derleyici onu dogrudan bu blogun BASLANGIC ADRESINE
// (1000) cevirir. Baska bir deyisle:
//
//   arr  ==  &arr[0]  ==  1000      (ucu de ayni deger, hep)
//
// p = arr; dedigimizde: p'nin kendi kutusuna (ayri, 8 baytlik) 1000
// degeri yazilir. arr'in uzerinde hicbir sey degismez, cunku arr zaten
// bir degisken degil, "1000" sayisinin yerini tutan bir isim.
//
//   p = arr;   // p'nin kutusuna: 1000 yazilir
//   *p;        // 1000 adresine git, oku -> 8
//
// Tek dogru model budur: arr, dizinin ilk elemaninin adresidir -- ne
// "1001'i iceren 1000'deki bir kutu" ne baska bir ara katman. "arr"
// yazdigin her yerde (sizeof ve &arr disinda) derleyici o an orada
// "1000" sayisini kullanir.

// =====================================================================
// 12. IZ SURME ALISTIRMALARI  [CEKIRDEK]
// =====================================================================
// Kural: her p = ... / p++ satirindan sonra p'nin NEREYI gosterdigini
// yeniden yaz.
//
// 12.1 (senin hatan: p = p + 2 satirini atlayip bastan cevapladin)
//   int arr[5] = {5, 10, 15, 20, 25};
//   int* p = arr;
//   p = p + 2;
//   cout << *p << " " << p[1] << " " << *(p - 1);
//   Cevap: 15 20 10. p arr[2]'de; p[1] = arr[3]; *(p - 1) = arr[1].
//
// 12.2 Sinav 7: 40 / 20 / 30 (bkz. 7).
// 12.3 Sinav, video 83: 5 (bkz. 5).

namespace iz {
    void demo()
    {
        cout << "--- 12. Iz surme cevaplari ---" << endl;
        int arr[5] = { 5, 10, 15, 20, 25 };
        int* p = arr;
        p = p + 2;
        cout << "  12.1: " << *p << " " << p[1] << " " << *(p - 1) << endl;

        int a[5];
        int* q;
        int z;
        for (int i = 0; i < 5; i++)
        {
            a[i] = i * i;
        }
        q = a;
        z = *(q + 1) + *(a + 2);
        cout << "  12.3: " << z << endl;
        cout << endl;
    }
}

int main()
{
    fark::demo();
    aritmetik::demo();
    uclu::demo();
    yurutme::demo();
    gezinti::demo();
    fonksiyon::demo();
    iz::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra 02_pointers_and_arrays.cpp -o program
