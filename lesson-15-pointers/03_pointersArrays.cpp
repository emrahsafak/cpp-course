#include<iostream>
using namespace std;

void demolariCalistir();   // demolar notun altinda; main onlari en sonda cagirir

int main()
{
	int x = 30;
	int* p = &x;

	cout << endl << p << " \n " << *p << " \n " << &x << " \n " << (*p) + 1 /* << " \n " << *(p + 1) */ << " \n" << p+1
		 << "\n" << p + 2 /* << " \n " << *(p + 2) */ << " \n" << *(p)+2;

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

	cout << endl << endl;
	cout << boolalpha;
	demolariCalistir();

}

// HARITA
//   Bir pointer'a tamsayi eklemek adresi BAYT degil ELEMAN kadar ilerletir.
//   Bir dizinin adi ifadede ilk elemanin adresine donusur. Unutulursa
//   akilda kalacak olan:
//   - p + 1 = adres + 1 * sizeof(int). Sonuc bir ADRES; * ile gidilmedikce
//     bellege dokunulmaz.
//   - * ve + nin SIRASI her seyi belirler: *(p + 1) once adres ilerletir sonra
//     okur, *p + 1 once okur sonra degere ekler.
//   - Adres ilerletmek her yerde yazilabilir ama orada GIDILECEK bir nesne
//     sadece dizinin icinde vardir. Tek bir int'in arkasina gitmek
//     undefined behavior.
//
//   Adresler asagida okunabilsin diye 1000, 2000 diye seciliyor. Gercekte hex
//   cikar ve her calistirmada degisir (ASLR); degismeyen sey aralarindaki
//   farktir.
//
// 1. ADRES VS ICERIK (pointer temeli: 15/001)
//   int x = 30; -> 4 baytlik kutu, adresi 1000 olsun (1000-1003).
//   int* p = &x; -> p'nin ICINE 1000 yazilir. p'nin kendisi ayri, 8 baytlik
//   bir kutudur (x64).
//       p     -> 1000   (p'nin icindeki adres)
//       &x    -> 1000   (p = &x oldugu icin ayni)
//       *p    -> 30     (1000'e git, int oku)
//   Once TIPE bak: p ve &x tipi int* -> cikti adres. *p tipi int -> cikti deger.
//
// 2. POINTER ARITHMETIC: +1 BIR SONRAKI ELEMAN DEMEK
//   p + 1 -> 1000 + 1 * sizeof(int) = 1004. p + 2 -> 1008.
//   Derleyici carpani pointer'in TIPINDEN bilir: int* icin 4, double* icin 8.
//   Bu satirlar sadece hesap yapar, bellege gitmez; bu yuzden yazdirmak
//   guvenlidir (dizi disinda bile, gosterdigimiz yere gitmedigimiz surece).
//   Demo: demo_aritmetik -> p+1 ile p arasi 4 bayt, double* icin 8.
//
// 3. PARANTEZIN YERI = ISLEMLERIN SIRASI
//   ifade       once            sonra            sonuc
//   ----------  --------------  ---------------  -------------
//   p + 2       adres + 8       -                adres (1008)
//   *(p + 2)    adres + 8       oraya git, oku   deger (UB, bolum 4)
//   *(p)+2      1000'e git: 30  30 + 2           deger (32)
//   (*p) + 1    1000'e git: 30  30 + 1           deger (31)
//   * zaten + dan once islenir; *(p)+2 ile *p + 2 aynidir. Adres uzerinde
//   toplama istiyorsan parantez SART: *(p + 2).
//
// 4. *(p + 1) NEDEN YORUM SATIRINDA: UNDEFINED BEHAVIOR
//   x tek bir int; 1004 ve 1008 ona ait degil. Orada hangi degiskenin
//   olacagi, hatta bir sey olup olmadigi garanti edilmez. Pointer'i bir
//   nesnenin disina gondermek ve oraya gitmek undefined behavior: standart
//   ne olacagini soylemez, derleyici her sey yapabilir.
//   Visual Studio Debug modunda gorulen -858993460: Debug, kullanilmayan
//   stack alanini bilerek 0xCC ile doldurur; 0xCCCCCCCC int olarak
//   -858993460 eder. Bu bir hata kodu degil, "burasi sahipsiz" isaretidir.
//   Release'de ya da g++'ta rastgele bir deger, cokme ya da baska bir
//   degiskenin degeri cikabilir. Bu yuzden calistirilmaz, yorumda durur.
//
// 5. DIZI: AYNI HESAP, BU SEFER GECERLI
//   int arr[] = { 3, 40, 50 }; -> boyut yazilmamis, derleyici sayar: 3.
//   C++ dizi elemanlarini YAN YANA koymayi garanti eder:
//       Adres   Icerik   Ad
//       2000    3        arr[0]
//       2004    40       arr[1]
//       2008    50       arr[2]
//   arr ifadede kullanilinca ilk elemanin adresine donusur (array decay):
//   arr -> &arr[0] -> 2000. Gerisi bolum 2'deki hesap:
//       arr + 1 -> 2004,  *(arr + 1) -> 40
//       arr + 2 -> 2008,  *(arr + 2) -> 50
//   x ornegiyle TEK fark: burada adresin arkasinda gercekten bir eleman var.
//   arr[i] ile *(arr + i) birebir aynidir; koseli parantez bu hesabin
//   kisaltmasidir.
//   Demo: demo_dizi -> arr[i] == *(arr + i) ve adresler 4'er artiyor.
//
// 6. arr BIR POINTER DEGIL: sizeof(arr) = 12
//   arr 12 baytlik blogun tamaminin adidir; icinde adres tutan ayri bir arr
//   kutusu yoktur. Kanit: sizeof(arr) = 3 * 4 = 12. Pointer olsaydi 8 cikardi.
//   sizeof derleme zamaninda hesaplanir. Ayni sebeple arr = baskaAdres ya da
//   arr++ yazilamaz; p ise baska yeri gosterecek sekilde degistirilebilir.
//   Tuzak: dizi bir fonksiyona gecince decay olur ve icerideki sizeof
//   pointer'in boyutunu (8) verir, dizininkini degil.
//   Demo: demo_sizeof -> 12 vs 8; fonksiyon parametresinde 8.

namespace demo_aritmetik
{
	void calistir()
	{
		cout << "[2] pointer arithmetic" << endl;
		int x = 30;
		int* p = &x;
		double d = 1.5;
		double* q = &d;

		// adresleri char* uzerinden cikararak aradaki BAYT farkini goruyoruz
		cout << "  int*    : (p+1) - p = "
		     << reinterpret_cast<char*>(p + 1) - reinterpret_cast<char*>(p) << " bayt" << endl;
		cout << "  double* : (q+1) - q = "
		     << reinterpret_cast<char*>(q + 1) - reinterpret_cast<char*>(q) << " bayt" << endl;
		cout << "  (p+1) - p, eleman cinsinden = " << (p + 1) - p << endl;
	}
}

namespace demo_dizi
{
	void calistir()
	{
		cout << "[5] dizi" << endl;
		int arr[] = { 3, 40, 50 };
		for (int i = 0; i < 3; ++i)
		{
			cout << "  arr[" << i << "] == *(arr + " << i << ") ? "
			     << (arr[i] == *(arr + i)) << ", deger = " << arr[i]
			     << ", arr[0]'dan uzaklik = "
			     << reinterpret_cast<char*>(arr + i) - reinterpret_cast<char*>(arr) << " bayt" << endl;
		}
		cout << "  arr == &arr[0] ? " << (arr == &arr[0]) << endl;
		cout << "  *arr + 1 = " << *arr + 1 << "   *(arr + 1) = " << *(arr + 1) << endl;
	}
}

namespace demo_sizeof
{
	// int dizi[] yazilsa da derleyici parametreyi int* dizi olarak gorur ve uyarir:
	//   warning: 'sizeof' on array function parameter 'dizi' will return size
	//   of 'int*' [-Wsizeof-array-argument]
	// Bu yuzden gercek tipi acikca yaziyoruz.
	void parametreBoyutu(int* dizi)
	{
		cout << "  fonksiyon icinde sizeof(dizi) = " << sizeof(dizi) << endl;
	}

	void calistir()
	{
		cout << "[6] sizeof" << endl;
		int arr[] = { 3, 40, 50 };
		int* p = arr;
		cout << "  sizeof(arr) = " << sizeof(arr) << endl;
		cout << "  sizeof(p)   = " << sizeof(p) << endl;
		cout << "  eleman sayisi = sizeof(arr) / sizeof(arr[0]) = "
		     << sizeof(arr) / sizeof(arr[0]) << endl;
		parametreBoyutu(arr);
	}
}

void demolariCalistir()
{
	demo_aritmetik::calistir();
	demo_dizi::calistir();
	demo_sizeof::calistir();
}

// CIKTI (adresler her calistirmada farkli):
//
// <x'in adresi>
//  30
//  <x'in adresi>
//  31
// <x'in adresi + 4>
// <x'in adresi + 8>
//  32
//
//
// <arr'in adresi> : 3
//  <arr'in adresi + 4> : 40
//  <arr'in adresi + 8> : 50
// 12
//
// [2] pointer arithmetic
//   int*    : (p+1) - p = 4 bayt
//   double* : (q+1) - q = 8 bayt
//   (p+1) - p, eleman cinsinden = 1
// [5] dizi
//   arr[0] == *(arr + 0) ? true, deger = 3, arr[0]'dan uzaklik = 0 bayt
//   arr[1] == *(arr + 1) ? true, deger = 40, arr[0]'dan uzaklik = 4 bayt
//   arr[2] == *(arr + 2) ? true, deger = 50, arr[0]'dan uzaklik = 8 bayt
//   arr == &arr[0] ? true
//   *arr + 1 = 4   *(arr + 1) = 40
// [6] sizeof
//   sizeof(arr) = 12
//   sizeof(p)   = 8
//   eleman sayisi = sizeof(arr) / sizeof(arr[0]) = 3
//   fonksiyon icinde sizeof(dizi) = 8
