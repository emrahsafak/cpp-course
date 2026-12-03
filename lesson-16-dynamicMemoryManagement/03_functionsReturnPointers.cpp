#include <iostream>
using namespace std;

int* fonksiyon() {
	int* p = new int;
	*p = 37;
	return p;
}


int main()
{
	int *ptr;
	ptr = fonksiyon();
	if (ptr != NULL)
	{
		cout << *ptr << endl;
		delete ptr;
	}

	return 0;
}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Konu: fonksiyonun pointer dondurmesi (return).
// Adresler okunabilsin diye secildi (fonksiyon'un p'si 1200, main'in ptr'si
// 1100 stack'te; heap kutusu 5000). Gercek adresler hex'tir ve her
// calistirmada degisir.
//
// SATIR: #include <iostream>
//   cout ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, endl kullanmayi saglar.
//
// SATIR: int* fonksiyon() {
//   Parametre almayan, donus tipi int* olan fonksiyon: geriye bir int'in
//   ADRESINI dondurur. Donus tipindeki * ile parametre/degisken
//   tanimindaki * ayni anlamdadir: "bu bir int adresidir".
//
// SATIR: int* p = new int;
//   HEAP'te isimsiz bir int kutusu (5000) ayrilir, adresi fonksiyonun
//   yerel degiskeni p'ye (stack, 1200) yazilir.
//   Neden new? Fonksiyon bitince stack'teki yerel degiskenleri (p dahil)
//   silinir; heap kutusu ise delete edilene kadar yasar. Disariya
//   dondurulen adresin, fonksiyon bittikten sonra da gecerli bir kutuyu
//   gostermesi gerekir. Bunu heap saglar.
//
// SATIR: *p = 37;
//   5000'e 37 yazilir.
//
// SATIR: return p;
//   p'nin DEGERI, yani 5000 adresi, cagirana kopyalanarak dondurulur
//   (deger kopyalama kurali; kopyalanan sey bir adres).
//
// SATIR: }   (fonksiyon'un sonu)
//   Fonksiyon biter: yerel p (1200) silinir. Heap'teki 37'lik kutu (5000)
//   silinmez; adresi artik main'e teslim edildi.
//
// SATIR: int main()
//   Programin giris noktasi.
//
// SATIR: int *ptr;
//   main'in stack'inde pointer kutusu (1100); henuz cop adres tutar.
//   Bir sonraki satirda dolduruluyor.
//
// SATIR: ptr = fonksiyon();
//   fonksiyon calisir, dondurdugu adres (5000) ptr'ye atanir.
//       ptr    | 1100 (stack) | 5000
//       [isim] | 5000 (heap)  | 37
//   Heap kutusunun sahipligi artik main'de: onu iade etmek main'in
//   sorumlulugudur.
//
// SATIR: if (ptr != NULL)
//   Donen pointer gecerli mi diye kontrol eder. Pointer donduren bir
//   fonksiyon basarisizlik durumunda NULL dondurebilir; kullanmadan once
//   kontrol etmek bu desenin standart parcasidir.
//
// SATIR: cout << *ptr << endl;
//   5000'deki degeri basar: 37.
//
// SATIR: delete ptr;
//   Heap kutusu iade edilir. new fonksiyonun icinde, delete main'de
//   yapildi: bir new'in delete'i baska bir fonksiyonda olabilir, onemli
//   olan her new icin tam bir delete yapilmasidir. Bu satir olmasaydi
//   memory leak olurdu.
//
// SATIR: return 0;
//   Program basariyla biter; ptr (stack) otomatik silinir.
//
// BEKLENEN CIKTI:
//   37
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra returnpointer.cpp -o program
