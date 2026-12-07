#include <iostream>
using namespace std;

void demolariCalistir();   // demolar notun altinda; main onlari en sonda cagirir

int main()
{
    int x = 7;
    int *p = &x;
    int y = *p + 8;
    int *z = &y;
    int w = *z + 5;
    cout << w;

    cout << endl << endl << boolalpha;
    demolariCalistir();
}

// HARITA
//   Soru: "Programin ciktisi ne olur?"  Cevap: 20.
//   Iki pointer, iki okuma, iki toplama. Unutulursa akilda kalacak olan:
//   - Once TIPE bak: z'nin tipi int* -> icinde adres var. 15 olan z degil, *z.
//   - *p + 8 = (*p) + 8: once git ve oku, sonra degere ekle.
//   - Pointer ile OKUMAK hicbir kutuyu degistirmez; y ve w hesaplanan
//     sonucun KOPYASINI tutar, x'e ya da y'ye bagli degildir.
//
//   Adresler okunabilsin diye secildi (x 1000, y 1004 ...). Gercekte hex'tir,
//   her calistirmada degisir ve derleyici degiskenleri yazilma sirasiyla yan
//   yana dizmek zorunda degildir. Cevap adreslere degil, "hangi kutu hangisini
//   gosteriyor" iliskisine baglidir.
//
// 1. IZ SURME: main SATIR SATIR
//   satir                | x | p    | y  | z    | w  | ne oldu
//   ---------------------+---+------+----+------+----+--------------------------
//   int x = 7;           | 7 | -    | -  | -    | -  | x kutusu: 1000
//   int *p = &x;         | 7 | 1000 | -  | -    | -  | p x'i gosterir
//   int y = *p + 8;      | 7 | 1000 | 15 | -    | -  | 1000'e git: 7, 7+8
//   int *z = &y;         | 7 | 1000 | 15 | 1004 | -  | z y'yi gosterir
//   int w = *z + 5;      | 7 | 1000 | 15 | 1004 | 20 | 1004'e git: 15, 15+5
//   cout << w;           |   |      |    |      |    | ekrana 20
//   Hicbir satir onceden acilmis bir kutuya YAZMIYOR; her satir ya yeni bir
//   kutu aciyor ya da var olani okuyor. Bu yuzden tablo yukaridan asagi tek
//   seferde okunuyor.
//
// 2. *p + 8 NEDEN (*p) + 8 (aritmetik temeli: pointerarrays bolum 3)
//   Unary * (dereference) +'dan once islenir. Yani:
//     *p + 8     -> once 1000'e git (7), sonra 7 + 8 = 15     (sonuc: deger)
//     *(p + 8)   -> once adres + 8*4 = 1032, sonra oraya git  (x'in disi: UB)
//   Soruda parantez yok, dolayisiyla deger matematigi yapiliyor.
//
// 3. TUZAK: z'NIN DEGERI 15 DEGIL
//   Sorunun asil sinadigi yer burasi. int *z = &y; satirindan sonra:
//     z   -> 1004   (tip int*, icinde y'nin adresi)
//     *z  -> 15     (tip int, o adresteki deger)
//     &z  -> 2008   (tip int**, z kutusunun kendi adresi)
//   "z kac?" sorusuna 15 demek, adres sorulan yerde deger soylemektir.
//   Once tipe bakilirsa hata yapilmaz: int* bir adrestir.
//
// 4. OKUMA KOPYA URETIR, BAG KURMAZ
//   y = *p + 8 satiri o anki 7'yi okuyup 15'i y'ye yazar ve isi biter.
//   Sonradan x degisse y degismez; y bir formul degil, bir sonuctur.
//   (Excel hucresi gibi dusunme; bu bir kopya.) Ayni sey w icin de gecerli.
//   Degisikligin geri yansimasi icin pointer ile YAZMAK gerekir: *p = ...
//   (call by pointer: pointerparams bolum 2).
//   Demo: demo_kopya -> x sonradan 100 olunca y ve w ayni kaliyor, *p 100.
//
// 5. ZINCIR: z'yi p'ye BAGLAMAK
//   Soruda iki ayri pointer var, her biri ayri bir int'i gosteriyor. Eger
//   z, y'yi degil p'nin kendisini gostermek isteseydi tipi int** olurdu
//   (pointer to pointer) ve x'e iki adimda gidilirdi: **z.
//   Demo: demo_cift -> int** ile x'e ulasip yazmak.

namespace demo_kopya
{
    void calistir()
    {
        cout << "[4] okuma kopya uretir" << endl;
        int x = 7;
        int* p = &x;
        int y = *p + 8;
        int* z = &y;
        int w = *z + 5;

        x = 100;   // hesaplamalardan SONRA x degisiyor
        cout << "  x = " << x << ", *p = " << *p << endl;
        cout << "  y = " << y << ", w = " << w << "   (degismedi)" << endl;
    }
}

namespace demo_tip
{
    void calistir()
    {
        cout << "[3] z ile *z ayni sey degil" << endl;
        int y = 15;
        int* z = &y;
        cout << "  z == &y ? " << (z == &y) << "   (z bir adres)" << endl;
        cout << "  *z = " << *z << "   (adresteki deger)" << endl;
        cout << "  sizeof(z) = " << sizeof(z) << ", sizeof(*z) = " << sizeof(*z) << endl;
    }
}

namespace demo_cift
{
    void calistir()
    {
        cout << "[5] pointer to pointer" << endl;
        int x = 7;
        int* p = &x;
        int** z = &p;   // z, p kutusunu gosterir

        cout << "  *z == p ? " << (*z == p) << ", **z = " << **z << endl;
        **z = 42;       // z -> p -> x, x'e yaz
        cout << "  **z = 42 sonrasi x = " << x << endl;
    }
}

void demolariCalistir()
{
    demo_tip::calistir();
    demo_kopya::calistir();
    demo_cift::calistir();
}

// CIKTI:
// 20
//
// [3] z ile *z ayni sey degil
//   z == &y ? true   (z bir adres)
//   *z = 15   (adresteki deger)
//   sizeof(z) = 8, sizeof(*z) = 4
// [4] okuma kopya uretir
//   x = 100, *p = 100
//   y = 15, w = 20   (degismedi)
// [5] pointer to pointer
//   *z == p ? true, **z = 7
//   **z = 42 sonrasi x = 42
