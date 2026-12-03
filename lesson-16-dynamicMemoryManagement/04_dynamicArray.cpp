#include <iostream>
using namespace std;




int main()
{

	int n;
	cout << "Lutfen kac adet tamsayi icerecegini yaziniz: ";
	cin >> n;

	int *p = new int[n];
	for (int i = 0;i < n;i++) {
		cin >> p[i];
	}

	int sum = 0;
	for (int i = 0;i < n;i++) {
		sum += p[i];
	}

	cout << "Sum: " << sum << endl;
	delete[] p;

	return 0;
}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Konu: dinamik dizi. Boyutu program CALISIRKEN kullanicinin belirledigi
// bir dizi, heap'te new[] ile olusturulup delete[] ile iade ediliyor.
// Adresler okunabilsin diye secildi (n = 3, dizi heap'te 5000'den
// baslasin). Gercek adresler hex'tir ve her calistirmada degisir.
//
// SATIR: #include <iostream>
//   cout, cin ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, cin, endl kullanmayi saglar.
//
// SATIR: int main()
//   Programin giris noktasi.
//
// SATIR: int n;
//   Dizinin eleman sayisini tutacak degisken. Henuz baslatilmadi;
//   bir sonraki cin ile dolduruluyor.
//
// SATIR: cout << "Lutfen kac adet tamsayi icerecegini yaziniz: ";
//   Kullaniciya boyutu sorar.
//
// SATIR: cin >> n;
//   Boyut ancak BURADA, program calisirken belli olur (run time).
//
// SATIR: int *p = new int[n];
//   HEAP'te n tane int'lik ARDISIK bir blok ayrilir (n = 3 icin 12 bayt),
//   ilk elemanin adresi (5000) p'ye yazilir.
//       p      | stack | 5000
//       p[0]   | 5000  | ???
//       p[1]   | 5004  | ???
//       p[2]   | 5008  | ???
//   Neden new? Normal bir dizi (int arr[5];) stack'te durur ve boyutu
//   DERLEME zamaninda bilinmek zorundadir: derleyici fonksiyonun stack
//   yerlesimini program calismadan cizer. n ise ancak calisma sirasinda
//   belli oldugu icin int arr[n]; standart C++'ta gecersizdir (Visual
//   Studio'da derleme hatasi). Boyutu calisma zamaninda belli olan
//   dizinin yeri de calisma zamaninda, heap'ten istenir.
//   new int[n] elemanlari BASLATMAZ: deger yazilmadan okunursa Visual
//   Studio Debug'da 0xCDCDCDCD (-842150451) gorunur. new int[n]() yazilsa
//   hepsi 0 ile baslardi. Burada bir sonraki dongu hepsini doldurdugu
//   icin sorun yok.
//   Dikkat: p sadece ILK elemanin adresini tutar; "kac eleman var"
//   bilgisini tasimaz. Boyut n degiskeninde ayrica tutulmak zorunda.
//
// SATIR: for (int i = 0;i < n;i++) {
//   i = 0 .. n-1: dizinin gecerli indisleri. Kosul i < n; i <= n
//   yazilsaydi son turda p[n]'e, yani dizinin DISINA yazilirdi
//   (buffer overflow).
//
// SATIR: cin >> p[i];
//   p[i] ile *(p + i) aynidir: p'den i eleman (i * 4 bayt) ileri git,
//   oraya kullanicinin yazdigi sayiyi koy. Pointer uzerinde [] kullanimi
//   normal dizideki gibi calisir.
//   cin her seferinde girdi tamponundan SIRADAKI sayiyi alir. Kullanici
//   n'den fazla sayi yazarsa fazlasi dizinin arkasina tasmaz; tamponda
//   bekler ve bu programda hic okunmaz.
//
// SATIR: }   (ilk dongunun sonu)
//   n eleman dolduruldu. n = 3 ve girdi 1 2 3 icin: p = {1, 2, 3}.
//
// SATIR: int sum = 0;
//   Toplami tutacak degisken; += ile birikecegi icin 0 ile baslatilmasi
//   sart (baslatilmasa cop degere eklenirdi).
//
// SATIR: for (int i = 0;i < n;i++) {
//   Dizinin elemanlarini tek tek gezmek icin ikinci dongu. Dizinin
//   tamamini tek seferde toplayan ya da basan hazir bir islem yoktur:
//   p sadece bir baslangic adresi oldugundan uzunlugu bilen sensin ve
//   gezme isini donguyle sen yaparsin.
//
// SATIR: sum += p[i];
//   sum = sum + p[i]. Her turda bir eleman toplama eklenir.
//
// SATIR: }   (ikinci dongunun sonu)
//   1 + 2 + 3 = 6.
//
// SATIR: cout << "Sum: " << sum << endl;
//   Toplami basar: Sum: 6.
//
// SATIR: delete[] p;
//   new[] ile alinan blok delete[] ile (koseli parantezli) iade edilir.
//   new -> delete, new[] -> delete[]; birini digerinin yerine kullanmak
//   undefined behavior'dir. Bu satir olmasaydi blok iade edilmeden
//   kalirdi (memory leak).
//   Visual Studio Debug, delete[] sirasinda blogun hemen onundeki ve
//   arkasindaki 4 baytlik "nobetci" alanlari (0xFDFDFDFD) kontrol eder;
//   dizinin disina yazilmissa burada "HEAP CORRUPTION DETECTED" verir.
//   delete[] p'den sonra p hala eski adresi tutar (dangling pointer);
//   program hemen bittigi icin burada kullanilmiyor. p devam edecek
//   olsaydi p = nullptr; yazmak iyi bir aliskanlik olurdu.
//
// SATIR: return 0;
//   Program basariyla biter; n, sum ve p (stack) otomatik silinir.
//
// BEKLENEN CIKTI (n = 3, girdi 1 2 3):
//   Lutfen kac adet tamsayi icerecegini yaziniz: 3
//   1 2 3
//   Sum: 6
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra dynamicarray.cpp -o program
