#include <iostream>
using namespace std;

int main()
{
	int x = 4;
	int y = 12;

	cout << " x'in degeri :" << x << endl;
	cout << " x'in adresi :" << &x << endl;

	cout << " y'in degeri :" << y << endl;
	cout << " y'in adresi :" << &y << endl;

	cout << endl;

	int* ptr; // Pointer icinde adres tutan yapidir.
	ptr = &y;
	cout << *ptr << endl;

	*ptr = 31;
	cout << y << " : " << &y << endl;

	ptr = &x;
	*ptr = 62;
	cout << x << " : " << &x << endl;



}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
//
// SATIR: #include <iostream>
//   cout ve endl'i iceren standart kutuphane header'ini dosyaya ekler.
//   Olmazsa derleyici cout'un ne oldugunu bilemez.
//
// SATIR: using namespace std;
//   std namespace'indeki isimleri std:: yazmadan kullanmayi saglar.
//   Ogrenirken pratik; buyuk projelerde isim cakismasi riski yuzunden
//   tercih edilmez.
//
// SATIR: int main()
//   Programin giris noktasi. Isletim sistemi .exe'yi calistirinca buradan
//   baslar. main'de return yazilmazsa derleyici otomatik return 0 ekler.
//
// SATIR: int x = 4;
//   Stack'te 4 bayt (sizeof(int)) yer ayrilir, icine 4 yazilir. Bu yerin
//   bir adresi vardir; "x" o adrese verilen isimdir.
//
// SATIR: int y = 12;
//   Ayni sekilde y icin ayri bir 4 baytlik yer, icinde 12.
//
// SATIR: cout << " x'in degeri :" << x << endl;
//   x'in ICERIGINI basar: 4.
//
// SATIR: cout << " x'in adresi :" << &x << endl;
//   &x = "x'in adresi" (address-of operatoru). Degeri degil, x'in
//   bellekteki yerini basar; 000000A1B2CFF6E4 gibi hex bir sayi.
//   Adres her calistirmada degisebilir: isletim sistemi programa her
//   seferinde farkli bir sanal bellek yerlesimi verebilir.
//
// SATIR: cout << " y'in degeri :" << y << endl;
//   y'nin icerigini basar: 12.
//
// SATIR: cout << " y'in adresi :" << &y << endl;
//   y'nin adresini basar. x ile y'nin adresleri farklidir: iki ayri park
//   yeri. Aralarindaki fark genelde 4'un kati olur, cunku bellek bayt bayt
//   adreslenir ve int 4 bayttir (derleyici araya bosluk da koyabilir).
//
// SATIR: cout << endl;
//   Ciktida bos bir satir birakir, iki bolumu gorsel olarak ayirir.
//
// SATIR: int* ptr; // Pointer icinde adres tutan yapidir.
//   int* = "int gosteren pointer" tipi. ptr deger degil ADRES saklar.
//   Tip neden int*? Derleyici o adreste kac bayt okuyacagini ve nasil
//   yorumlayacagini bilmek zorunda: adres baslangici, tip okuma kuralini
//   verir. x64'te pointer'in kendisi 8 bayttir (64-bit adres).
//   Bu satirda ptr baslatilmadi; icinde cop (rastgele) bir adres var.
//   Bu haliyle *ptr kullanmak undefined behavior olurdu. Burada guvenli,
//   cunku bir sonraki satirda gecerli bir adres atanip ancak ondan sonra
//   kullaniliyor. Tanimlarken baglamak (int* ptr = &y;) bu riski hic
//   dogurmaz; hedef yoksa int* ptr = nullptr; yazilir.
//
// SATIR: ptr = &y;
//   y'nin adresi ptr'ye yazilir. Artik ptr y'yi gosterir.
//   Dikkat: & burada bir IFADE icinde, yani "adresini al" demek.
//   int& r = y; gibi bir TIP tanimindaki & ise reference'tir. Ayni sembol,
//   baglama gore farkli anlam.
//
// SATIR: cout << *ptr << endl;
//   *ptr = dereference: "ptr'nin gosterdigi adrese git, oradaki degeri
//   oku". O adres y'nin yeri oldugu icin 12 basar.
//   Yine baglam kurali: int* ptr tanimindaki * tip parcasidir, burada
//   ifade icindeki * ise "adresteki degere git" operatorudur.
//
// SATIR: *ptr = 31;
//   ptr'nin gosterdigi adrese 31 yazar. y'nin adi hic gecmedi ama y
//   degisti, cunku ptr ile y ayni park yerine bakiyor.
//
// SATIR: cout << y << " : " << &y << endl;
//   Kaniti: y artik 31. Adres ilk basilanla ayni; deger degisti, yer
//   degismedi.
//
// SATIR: ptr = &x;
//   Pointer'in KENDISI degisir: artik x'i gosterir. y'ye dokunulmaz,
//   y 31 olarak kalir. ptr = ... oku cevirir; *ptr = ... hedefe yazar.
//
// SATIR: *ptr = 62;
//   Yeni hedef olan x'in yerine 62 yazilir.
//
// SATIR: cout << x << " : " << &x << endl;
//   x artik 62, adresi ilk basilanla ayni. Tek bir pointer sirayla iki
//   farkli degiskeni degistirdi.
//
// BEKLENEN CIKTI (adresler her calistirmada farkli olabilir):
//    x'in degeri :4
//    x'in adresi :<x'in adresi>
//    y'in degeri :12
//    y'in adresi :<y'nin adresi>
//
//   12
//   31 : <y'nin adresi>
//   62 : <x'in adresi>
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra pointers.cpp -o program
