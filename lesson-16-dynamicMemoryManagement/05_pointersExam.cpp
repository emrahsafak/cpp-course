#include <iostream>

using namespace std;
int main() {
	// Programlama Sınav - Mülakat Sorusu
	// Aşağıdaki programın çıktısı nedir?

	int a[5], *p, z;

	for (int i = 0;i < 5;i++)
		a[i] = i * i;

	p = a;
	z = *(p + 1) + *(a + 2);
	cout << z;

}

// ============================================================
// KODUN ACIKLAMASI
// ============================================================
// SATIR: #include <iostream>
//   cout'un tanimli oldugu standart kutuphaneyi ekler.
//   Preprocessor bu satiri derlemeden once dosyanin icerigiyle degistirir.
//
// SATIR: using namespace std;
//   std namespace'indeki isimleri (cout) std:: yazmadan kullanmayi saglar.
//   Kucuk orneklerde rahat; buyuk projelerde isim cakismasi riski yuzunden kacinilir.
//
// SATIR: int main() {
//   Programin giris noktasi. Isletim sistemi calistirmayi buradan baslatir.
//   return yazilmazsa main icin derleyici otomatik return 0 ekler.
//
// SATIR: // Programlama Sınav - Mülakat Sorusu
//   Tek satirlik yorum. // satirin sonuna kadar her seyi yok sayar.
//
// SATIR: // Aşağıdaki programın çıktısı nedir?
//   Sorunun kendisi; yine yorum, derlenmez.
//
// SATIR: int a[5], *p, z;
//   Uc degisken birden tanimlanir:
//   a -> int[5]: stack'te yan yana (contiguous) 5 int, 5 x 4 = 20 bayt.
//   p -> int*: bir int'in ADRESINI tutan pointer. '*' sadece p'ye aittir.
//   z -> duz int. Hepsi su an uninitialized (cop deger).
//
// SATIR: for (int i = 0;i < 5;i++)
//   i = 0,1,2,3,4 icin 5 tur doner. i sadece dongu icinde yasar (scope).
//   i < 5 sinir kosulu: a[5] diye bir eleman YOK, son indeks 4.
//
// SATIR: a[i] = i * i;
//   Her elemana indeksinin karesini yazar -> a = {0, 1, 4, 9, 16}.
//   a = 0x1000 ise: a[0]@0x1000, a[1]@0x1004, a[2]@0x1008 (her adim 4 bayt).
//
// SATIR: p = a;
//   Array-to-pointer decay: dizi adi ifadede ilk elemanin adresine donusur,
//   yani a -> &a[0]. Artik p de 0x1000'i gosterir.
//   Fark: p'ye yeni adres atanabilir, a'ya atanamaz.
//
// SATIR: z = *(p + 1) + *(a + 2);
//   Pointer arithmetic: p + 1 bir BAYT degil bir ELEMAN ilerler
//   -> 0x1000 + 1 x sizeof(int) = 0x1004. Bastaki * (dereference) oradaki
//   degeri okur -> a[1] = 1.
//   a + 2 -> decay + 2 eleman -> 0x1008 -> *(...) = a[2] = 4.
//   z = 1 + 4 = 5. Kural: a[i] derleyici icin birebir *(a + i) demektir.
//
// SATIR: cout << z;
//   5 yazar. endl olmadigi icin imlec ayni satirda kalir.
//
// SATIR: }
//   main biter; return 0 otomatik eklenir, program basariyla sonlanir.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra pointers.cpp -o program
