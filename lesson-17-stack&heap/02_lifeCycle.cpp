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

// HARITA
// Bir dizinin adi, ifadede ilk elemanin adresine donusur; pointer'a 1
// eklemek 1 BAYT degil 1 ELEMAN ilerletir; a[i] derleyici icin birebir
// *(a + i) demektir. Bu uc kural bilinirse soru tek satirda cozulur: 1 + 4 = 5.
//
// ------------------------------------------------------------
// 1. TANIM: UC DEGISKEN, UC FARKLI TIP
// ------------------------------------------------------------
// int a[5], *p, z;
//   a -> int[5] : stack'te yan yana (contiguous) 5 int, 20 bayt.
//   p -> int*   : bir int'in ADRESINI tutar. '*' sadece p'ye yapisir,
//                 z'ye degil. (int* p, z; yazilsa bile z yine duz int.)
//   z -> int    : duz deger.
// Uculu de su an uninitialized: icerikleri cop.
// Tuzak: soruyu cozerken once TIPE bak. p'nin icinde deger degil adres var.
//
// ------------------------------------------------------------
// 2. DONGU DIZIYI DOLDURUR (durumu degistiren satir)
// ------------------------------------------------------------
// a[i] = i * i;  i = 0..4
//
//   adres    indeks   icerik
//   0x1000   a[0]     0
//   0x1004   a[1]     1
//   0x1008   a[2]     4
//   0x100C   a[3]     9
//   0x1010   a[4]     16
//
// i < 5: a[5] diye eleman yok; a[5]'e yazmak undefined behavior olurdu.
// Bu tabloyu atlayip "a'nin ilk degerleri" ile devam etmek, bu tip
// sorularin klasik hatasi. Cevap tamamen bu tabloya dayaniyor.
//
// ------------------------------------------------------------
// 3. p = a;  ARRAY-TO-POINTER DECAY
// ------------------------------------------------------------
// Ifadede dizi adi, ilk elemanin adresine donusur: a -> &a[0] -> 0x1000.
//
//   p [ 0x1000 ] ---> a[0] [ 0 ]
//
// Fark: p bir degisken, yeni adres atanabilir (p = p + 2 gecerli).
// a ise dizinin kendisi; a = ... derlenmez. (Ayrinti: 15/001.)
//
// ------------------------------------------------------------
// 4. z = *(p + 1) + *(a + 2);  POINTER ARITHMETIC
// ------------------------------------------------------------
// Adim adim, once tip:
//   p + 1        tip int*  -> 0x1000 + 1 * sizeof(int) = 0x1004   (ADRES)
//   *(p + 1)     tip int   -> 0x1004'teki icerik      = 1        (DEGER)
//   a + 2        tip int*  -> decay + 2 eleman        = 0x1008   (ADRES)
//   *(a + 2)     tip int   -> 0x1008'deki icerik      = 4        (DEGER)
//   z = 1 + 4 = 5
//
// Kural: a[i] == *(a + i). Yani satir aslinda z = p[1] + a[2] demek.
// p ile a burada ayni adresi tuttugu icin ikisiyle de ayni diziye
// ulasiliyor; sorunun "karistirma" numarasi sadece bu.
//
// Neden eleman eleman? Derleyici p'nin int* oldugunu bilir, +1'i
// sizeof(int) ile carpar. double* olsaydi her adim 8 bayt olurdu.
//
// ------------------------------------------------------------
// 5. IZ SURME ALISTIRMASI (cevaplar altta)
// ------------------------------------------------------------
// Ayni dizi {0, 1, 4, 9, 16}, p = a iken:
//   a) *p + 3            b) *(p + 3)
//   c) p[4] - a[1]       d) p = p + 2; sonra *p + p[1]
//
// Cevaplar:
//   a) 3   -> once *p = 0, sonra +3. Parantez yok: dereference once.
//   b) 9   -> once adres 3 eleman ilerler, sonra okunur: a[3].
//   c) 15  -> 16 - 1.
//   d) 13  -> p artik &a[2]; *p = 4, p[1] = *(p+1) = a[3] = 9.
//
// CIKTI: 5   (endl yok, imlec ayni satirda kalir)
// COMPILE: g++ -std=c++17 -Wall -Wextra pointers.cpp -o program
