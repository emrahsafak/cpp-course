#include <iostream>
using namespace std;

void demolariCalistir();   // demolar notun altinda; main onlari en sonda cagirir

int main()
{
    int arr[5] = {10, 20, 30, 40, 50};
    int* ptr1 = arr;
    int* ptr2 = arr + 3;

    cout << "ptr2'nin tuttugu deger: " << *ptr2 << endl;

    ptr1++;
    ptr2--;

    cout << "ptr1'in tuttugu deger: " << *ptr1 << endl;
    cout << "ptr2'nin tuttugu deger: " << *ptr2 << endl;

    cout << endl << boolalpha;
    demolariCalistir();
    return 0;
}

// HARITA
//   Soru: "Kodun ekran ciktisi ne olur?"  Dogru secenek: 40 / 20 / 30.
//   Iki pointer ayni dizinin icinde ileri geri kaydiriliyor. Unutulursa
//   akilda kalacak olan:
//   - ptr++ / ptr-- pointer'in KENDI kutusuna yeni adres yazar; dizideki
//     degerlere dokunmaz, sadece okun ucu kayar.
//   - *(ptr - 1) sadece bakar, ptr yerinde kalir. ptr-- ise kalici olarak
//     tasir; sonraki her *ptr yeni adrese gore okunur.
//   - Kaydirilabilen sey pointer DEGISKENDIR; dizinin adi kaydirilamaz.
//
//   Adresler okunabilsin diye dizi 1000'den baslatildi. Gercekte hex'tir ve
//   her calistirmada degisir; elemanlar arasindaki 4 baytlik fark degismez.
//
// 1. BASLANGIC: IKI POINTER, BIR DIZI
//   (array decay ve arr + i: pointerarrays bolum 5)
//       Adres   Icerik   Ad
//       1000    10       arr[0]   <- ptr1 = arr       (arr -> &arr[0])
//       1004    20       arr[1]
//       1008    30       arr[2]
//       1012    40       arr[3]   <- ptr2 = arr + 3   (1000 + 3*4)
//       1016    50       arr[4]
//   *ptr2 = 1012'ye git, oku = 40. Ilk satir 40 basar.
//   Soru metnindeki "tuttugu deger" aslinda *ptr2'dir; ptr2'nin TUTTUGU sey
//   1012 adresidir. Once tipe bak: ptr2 int* -> adres, *ptr2 int -> deger.
//
// 2. ptr1++ VE ptr2--: POINTER'IN KENDISI DEGISIYOR
//   ptr1++ ile ptr1 = ptr1 + 1 ayni seydir: hesaplanan adres ptr1'in
//   kutusuna YAZILIR. Bir eleman = 4 bayt:
//       ptr1: 1000 -> 1004   (artik arr[1] = 20)
//       ptr2: 1012 -> 1008   (artik arr[2] = 30)
//   Dizinin 5 kutusunda hicbir sey degismedi. Degisen tek sey iki pointer
//   kutusunun icindeki adres.
//
// 3. IZ SURME
//   satir            | ptr1 | ptr2 | cikti
//   -----------------+------+------+------
//   ptr1 = arr       | 1000 | -    |
//   ptr2 = arr + 3   | 1000 | 1012 |
//   cout *ptr2       | 1000 | 1012 | 40
//   ptr1++           | 1004 | 1012 |
//   ptr2--           | 1004 | 1008 |
//   cout *ptr1       | 1004 | 1008 | 20
//   cout *ptr2       | 1004 | 1008 | 30
//   Tuzak: ptr2'yi ilk degerinden (arr + 3) okuyup ptr2-- satirini atlamak
//   ikinci ptr2 satirina 40 dedirtir. Durum degistiren satir burada ptr2--.
//
// 4. BAKMAK VS KAYDIRMAK
//   *(ptr2 - 1) -> adres - 4'e bak, oku; ptr2'nin kutusu ayni kalir.
//   ptr2--      -> ptr2'nin kutusuna adres - 4 yazilir; kalici.
//   Demo: demo_bak_kaydir.
//
// 5. IKI POINTER ARASI FARK
//   Ayni dizinin icindeki iki pointer'i cikarmak, aralarindaki ELEMAN
//   sayisini verir (bayt degil): (1008 - 1004) / 4 = 1. Bu sayede bir
//   pointer'in dizide kacinci elemani gosterdigi bulunur: ptr - arr.
//   Farkli dizilerdeki pointer'lari cikarmak undefined behavior'dir.
//   Demo: demo_fark.
//
// 6. arr++ NEDEN YAZILAMAZ
//   arr 20 baytlik blogun adidir; icinde degistirilebilir bir adres kutusu
//   yoktur (pointerarrays bolum 6). ++ bir kutuya yazmak ister, yazacak
//   kutu yok. g++'in gercek mesaji:
//     // arr++;
//     // error: lvalue required as increment operand
//   lvalue: adresi olan, uzerine yazilabilen bir kutu demek. arr ifadede
//   gecici bir adres degerine donustugu icin uzerine yazilamaz.
//
// 7. TUZAK: *ptr++ ILE (*ptr)++
//   Postfix ++, *'dan once baglanir:
//     *ptr++   -> *(ptr++): o anki elemani oku, SONRA pointer'i kaydir.
//     (*ptr)++ -> pointer yerinde kalir, gosterdigi DEGER 1 artar.
//   Ilki dizide gezinmektir, ikincisi diziyi degistirmektir.
//   Demo: demo_oncelik.

namespace demo_bak_kaydir
{
    void calistir()
    {
        cout << "[4] bakmak vs kaydirmak" << endl;
        int arr[5] = {10, 20, 30, 40, 50};
        int* ptr2 = arr + 3;

        cout << "  *(ptr2 - 1) = " << *(ptr2 - 1)
             << ", sonra *ptr2 = " << *ptr2 << "   (yerinde kaldi)" << endl;
        ptr2--;
        cout << "  ptr2-- sonrasi *ptr2 = " << *ptr2 << "   (kaydi)" << endl;
    }
}

namespace demo_fark
{
    void calistir()
    {
        cout << "[5] pointer farki" << endl;
        int arr[5] = {10, 20, 30, 40, 50};
        int* ptr1 = arr + 1;
        int* ptr2 = arr + 2;

        cout << "  ptr2 - ptr1 = " << ptr2 - ptr1 << " eleman" << endl;
        cout << "  ptr1 dizinin " << ptr1 - arr << ". indisinde, ptr2 "
             << ptr2 - arr << ". indisinde" << endl;
    }
}

namespace demo_oncelik
{
    void calistir()
    {
        cout << "[7] *ptr++ vs (*ptr)++" << endl;
        int arr[3] = {10, 20, 30};
        int* ptr = arr;

        int okunan = *ptr++;
        cout << "  *ptr++   -> okunan = " << okunan << ", simdi *ptr = " << *ptr
             << ", arr[0] = " << arr[0] << endl;

        (*ptr)++;
        cout << "  (*ptr)++ -> *ptr = " << *ptr << ", arr[1] = " << arr[1]
             << ", ptr hala arr + 1 mi? " << (ptr == arr + 1) << endl;
    }
}

void demolariCalistir()
{
    demo_bak_kaydir::calistir();
    demo_fark::calistir();
    demo_oncelik::calistir();
}

// CIKTI:
// ptr2'nin tuttugu deger: 40
// ptr1'in tuttugu deger: 20
// ptr2'nin tuttugu deger: 30
//
// [4] bakmak vs kaydirmak
//   *(ptr2 - 1) = 30, sonra *ptr2 = 40   (yerinde kaldi)
//   ptr2-- sonrasi *ptr2 = 30   (kaydi)
// [5] pointer farki
//   ptr2 - ptr1 = 1 eleman
//   ptr1 dizinin 1. indisinde, ptr2 2. indisinde
// [7] *ptr++ vs (*ptr)++
//   *ptr++   -> okunan = 10, simdi *ptr = 20, arr[0] = 10
//   (*ptr)++ -> *ptr = 21, arr[1] = 21, ptr hala arr + 1 mi? true
