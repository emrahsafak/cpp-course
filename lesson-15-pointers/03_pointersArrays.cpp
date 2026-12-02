#include<iostream>
using namespace std;


int main()
{
	int x = 30;
	int* p = &x;

	cout << endl << p << " \n " << *p << " \n " << &x << " \n " << (*p) + 1 << " \n " << *(p + 1) << " \n" << p+1
		 << "\n" << p + 2 << " \n " << *(p + 2) << " \n" << *(p)+2;

	/*cout << x << endl;
	cout << p << endl;
	cout << *p << endl;
	cout << &x << endl;
	*/
	cout << endl;
	cout << endl;
	cout << endl;

	int arr[] = { 3, 40, 50 };
	cout << arr << " : " << *arr << " \n " << arr + 1 << " : " << *(arr + 1) << " \n " << arr + 2 << " : " << *(arr + 2) << endl;
	cout << sizeof(arr);



}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Not: asagidaki adresler (1000, 1004 ...) okunabilsin diye seciliyor.
// Gercek adresler hex'tir (0000001F3DD9F9C4 gibi) ve ASLR yuzunden her
// calistirmada degisir. Degismeyen sey aralarindaki farktir: bellek BAYT
// bayt adreslenir, int 4 bayt yer kaplar, dolayisiyla bir sonraki int
// 4 adres ileridedir.
//
// SATIR: #include<iostream>
//   cout ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, endl kullanmayi saglar.
//
// SATIR: int main()
//   Programin giris noktasi. return yazilmamis; main'e ozel olarak
//   derleyici sona otomatik return 0 ekler.
//
// SATIR: int x = 30;
//   Stack'te 4 baytlik bir kutu ayrilir, icine 30 yazilir.
//   Adresi 1000 olsun: x 1000, 1001, 1002, 1003 numarali 4 bayti kaplar.
//   x'in adresi = ilk baytinin adresi = 1000.
//
// SATIR: int* p = &x;
//   p, int* tipinde bir pointer: icinde bir int'in ADRESI durur.
//   &x = 1000 oldugu icin p'nin icine 1000 yazilir. p'nin kendisi de
//   ayri bir kutudur: x64'te 8 bayt, kendi adresi vardir (&p).
//
//       Adres   Icerik   Ad
//       1000    30       x       (4 bayt: 1000-1003)
//       1004    ????     -       (hicbir degiskene ait degil)
//       1008    ????     -       (hicbir degiskene ait degil)
//       ....    1000     p       (8 bayt, yeri derleyiciye bagli)
//
//   Dikkat: x tek bir int'tir, dizi degildir. 1004 ve 1008 x'e ait degil;
//   orada hangi degiskenin olacagi (ya da hic olmayacagi) garanti edilmez.
//
// SATIR: cout << endl << p << " \n " << *p << " \n " << &x << " \n " << (*p) + 1 << " \n " << *(p + 1) << " \n" << p+1
//        << "\n" << p + 2 << " \n " << *(p + 2) << " \n" << *(p)+2;
//   Iki satira bolunmus TEK bir cout ifadesi; noktali virgul en sonda.
//   Parcalari soldan saga:
//   - endl        : once bos bir satir.
//   - p           : p'nin ICI, yani bir adres -> 1000.
//   - *p          : 1000'e git, oradaki int'i oku -> 30.
//   - &x          : x'in adresi -> 1000. p ile ayni cikar, cunku p = &x.
//   - (*p) + 1    : ONCE git ve oku (30), SONRA degere 1 ekle -> 31.
//                   Parantez gereksiz ama okumayi kolaylastirir;
//                   * zaten + dan once islenir.
//   - *(p + 1)    : ONCE adresi 1 int ilerlet (1000 + 4 = 1004), SONRA
//                   oraya git ve 4 bayti int olarak oku. 1004 x'e ait
//                   degil: pointer arithmetic sadece bir dizinin icinde
//                   anlamlidir, burada undefined behavior. Visual Studio
//                   Debug modu kullanilmayan stack alanini bilerek 0xCC
//                   ile doldurur; 0xCCCCCCCC int olarak -858993460 eder.
//                   Bu bir hata kodu degil, "burasi sahipsiz" isaretidir.
//                   Release modunda ya da baska derleyicide rastgele bir
//                   deger cikar.
//   - p+1         : Sadece adres hesabi, bir yere gidilmez -> 1004.
//                   +1 "bir bayt" degil "bir sonraki int" demektir:
//                   adres + 1 * sizeof(int) = adres + 4.
//   - p + 2       : 2 int ileri -> 1000 + 8 = 1008.
//   - *(p + 2)    : 1008'e git ve oku. Yine x'in disi, undefined behavior;
//                   Debug'da genelde yine -858993460.
//   - *(p)+2      : *p + 2 ile ayni: once oku (30), sonra 2 ekle -> 32.
//   Uc ifadenin farki SIRADADIR:
//     p + 2      -> sadece adres matematigi (sonuc: adres)
//     *(p + 2)   -> once adres matematigi, sonra git   (sonuc: deger)
//     *(p)+2     -> once git, sonra deger matematigi    (sonuc: deger)
//
// SATIR: /*cout << x << endl;
//   Cok satirli yorum blogunun baslangici. /* ile */ arasindaki her sey
//   derleyici tarafindan yok sayilir. Asagidaki dort satir, ustteki
//   tek satirlik cout'un parca parca yazilmis onceki hali; artik
//   calismiyor, referans olarak duruyor.
//
// SATIR: cout << p << endl;
//   (Yorum icinde) p'nin icindeki adresi basardi.
//
// SATIR: cout << *p << endl;
//   (Yorum icinde) adresteki degeri, 30'u basardi.
//
// SATIR: cout << &x << endl;
//   (Yorum icinde) x'in adresini basardi; p ile ayni.
//
// SATIR: */
//   Yorum blogunun sonu.
//
// SATIR: cout << endl;
//   Bir satir asagi iner.
//
// SATIR: cout << endl;
//   Bir satir daha.
//
// SATIR: cout << endl;
//   Ucuncu bos satir; iki bolumun ciktisini gorsel olarak ayirir.
//
// SATIR: int arr[] = { 3, 40, 50 };
//   Uc int'lik bir dizi. [] icine boyut yazilmamis; derleyici elemanlari
//   sayip boyutu 3 yapar. Elemanlar bellekte YAN YANA durur; bunu C++
//   dizilere garanti eder. Gercek yerlesim (dizinin basi 2000 olsun):
//
//       Adres   Icerik   Ad
//       2000    3        arr[0]
//       2004    40       arr[1]
//       2008    50       arr[2]
//
//   Toplam 12 bayt. "arr" bu 12 baytlik blogun tamaminin adidir;
//   icinde adres saklayan AYRI bir arr kutusu YOKTUR. Isimler sadece
//   derleyici icindir; program calisirken bellekte sadece bu 3 int vardir.
//
// SATIR: cout << arr << " : " << *arr << " \n " << arr + 1 << " : " << *(arr + 1) << " \n " << arr + 2 << " : " << *(arr + 2) << endl;
//   - arr         : Bir ifadede kullanilinca dizinin adi otomatik olarak
//                   ilk elemanin adresine donusur (array decay):
//                   arr -> &arr[0] -> 2000.
//   - *arr        : 2000'e git, oku -> 3. arr[0] ile ayni.
//   - arr + 1     : 1 int ileri -> 2004.
//   - *(arr + 1)  : 2004'e git, oku -> 40. arr[1] ile ayni.
//   - arr + 2     : 2 int ileri -> 2008.
//   - *(arr + 2)  : 2008'e git, oku -> 50. arr[2] ile ayni.
//   Burada ayni pointer arithmetic GECERLIDIR, cunku 2004 ve 2008 dizinin
//   kendi elemanlaridir. x ornegindeki *(p + 1) ile tek fark bu: orada
//   adresin arkasinda bir eleman yoktu, burada var.
//   Kural: arr[i] ile *(arr + i) birebir aynidir; koseli parantez,
//   derleyicinin arka planda yaptigi bu hesabin kisaltmasidir.
//   Dikkat: *(arr + 1) ile *arr + 1 farklidir. *arr + 1 = (*arr) + 1 =
//   3 + 1 = 4 olurdu; parantez, toplamanin adres uzerinde yapilmasini
//   saglar.
//   Ciktida adreslerin son haneleri 4'er artar (hex: ...08, ...0C, ...10).
//
// SATIR: cout << sizeof(arr);
//   sizeof bir seyin bellekte kac bayt kapladigini verir; derleme
//   zamaninda hesaplanir. Sonuc 12 = 3 eleman * 4 bayt. Bu, arr icin
//   ayrica bir adres kutusu ayrilmadiginin kanitidir: arr bir pointer
//   olsaydi sizeof 8 cikardi (x64'te her pointer 8 bayt). Ayni sebeple
//   arr'a yeni bir adres atanamaz ve arr++ yazilamaz; bir pointer (p)
//   ise baska yeri gosterecek sekilde degistirilebilir.
//
// BEKLENEN CIKTI (adresler her calistirmada farkli; Debug modunda):
//
//   <x'in adresi>
//    30
//    <x'in adresi>
//    31
//    -858993460            (undefined behavior; ortama gore degisir)
//   <x'in adresi + 4>
//   <x'in adresi + 8>
//    -858993460            (undefined behavior; ortama gore degisir)
//   32
//
//
//   <arr'in adresi> : 3
//    <arr'in adresi + 4> : 40
//    <arr'in adresi + 8> : 50
//   12
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra pointerarrays.cpp -o program
