#include <iostream>
using namespace std;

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
    return 0;
}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Soru: "Asagidaki kodun ekran ciktisi ne olur?"
// Dogru secenek: 40 / 20 / 30
// Adresler okunabilsin diye secildi (dizi 1000'den baslasin). Gercek
// adresler hex'tir ve her calistirmada degisir; elemanlar arasindaki
// 4 baytlik fark ise degismez.
//
// SATIR: #include <iostream>
//   cout ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, endl kullanmayi saglar.
//
// SATIR: int main()
//   Programin giris noktasi.
//
// SATIR: int arr[5] = {10, 20, 30, 40, 50};
//   5 int'lik dizi; elemanlar bellekte yan yana. 5 x 4 = 20 bayt.
//       Adres   Icerik   Ad        (kapladigi baytlar)
//       1000    10       arr[0]    1000-1003
//       1004    20       arr[1]    1004-1007
//       1008    30       arr[2]    1008-1011
//       1012    40       arr[3]    1012-1015
//       1016    50       arr[4]    1016-1019
//   Tablodaki adres, elemanin kapladigi ilk baytin adresidir.
//   sizeof(arr) = 20.
//
// SATIR: int* ptr1 = arr;
//   Dizinin adi bir ifadede ilk elemanin adresine donusur (array decay):
//   arr -> &arr[0] -> 1000. ptr1'in icine 1000 yazilir; ptr1 arr[0]'i
//   (10) gosterir.
//
// SATIR: int* ptr2 = arr + 3;
//   arr + 3 = ilk elemandan 3 ELEMAN ileri, bayt olarak 3 x 4 = 12 ileri:
//   1000 + 12 = 1012. ptr2 arr[3]'u (40) gosterir.
//   +3 "3 bayt" degil "3 int" demektir; derleyici sizeof(int) ile carpar.
//
// SATIR: cout << "ptr2'nin tuttugu deger: " << *ptr2 << endl;
//   *ptr2 = "ptr2'deki adrese (1012) git, oku" = 40.
//   Not: ptr2'nin TUTTUGU sey aslinda bir adrestir (1012); soru metnindeki
//   "tuttugu deger" ifadesi, gosterdigi degeri (*ptr2) kastediyor.
//
// SATIR: ptr1++;
//   ptr1 = ptr1 + 1 ile ayni: ptr1'in KENDI kutusuna yeni bir adres
//   yazilir (atama). 1 eleman ileri = 4 bayt: 1000 -> 1004.
//   Dizideki degerlere dokunulmaz; sadece okun ucu arr[1]'e kayar.
//
// SATIR: ptr2--;
//   ptr2 = ptr2 - 1: 1 eleman geri = 4 bayt: 1012 -> 1008.
//   ptr2 artik arr[2]'yi (30) gosterir.
//   Fark: *(ptr2 - 1) yazilsaydi sadece bir onceki elemana BAKILIRDI,
//   ptr2 yerinde kalirdi. ++ / -- ise pointer'in kendisini kalici olarak
//   degistirir; bundan sonraki her *ptr2 yeni adrese gore okunur.
//   Dizinin adi bununla kaydirilamaz: arr++ derleme hatasi verir, cunku
//   dizi sabit bir bloktur; sadece pointer degisken kaydirilabilir.
//
// SATIR: cout << "ptr1'in tuttugu deger: " << *ptr1 << endl;
//   ptr1 = 1004 -> *ptr1 = 20.
//
// SATIR: cout << "ptr2'nin tuttugu deger: " << *ptr2 << endl;
//   ptr2 = 1008 -> *ptr2 = 30.
//
// SATIR: return 0;
//   Programin basariyla bittigini isletim sistemine bildirir.
//
// DURUM TAKIBI:
//   satir            ptr1    ptr2    cikti
//   ptr1 = arr       1000    -
//   ptr2 = arr + 3   1000    1012
//   cout *ptr2       1000    1012    40
//   ptr1++           1004    1012
//   ptr2--           1004    1008
//   cout *ptr1       1004    1008    20
//   cout *ptr2       1004    1008    30
//
// BEKLENEN CIKTI:
//   ptr2'nin tuttugu deger: 40
//   ptr1'in tuttugu deger: 20
//   ptr2'nin tuttugu deger: 30
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra pointertest.cpp -o program
