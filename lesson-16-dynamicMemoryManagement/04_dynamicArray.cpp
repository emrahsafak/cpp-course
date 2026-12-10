// Harita: boyutu program CALISIRKEN belli olan bir dizi heap'te new[] ile
// olusturulur, delete[] ile iade edilir. Akilda kalacak:
// - Stack dizisinin boyutu derleme zamaninda bilinmeli; bilinmiyorsa yer
//   heap'ten istenir.
// - p sadece ilk elemanin adresidir; boyutu bilmez, n'i ayrica tutarsin.
// - new -> delete, new[] -> delete[]. Karistirmak undefined behavior.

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

// Adresler okunabilsin diye secildi: n = 3, dizi heap'te 5000'den baslar.
// Gercek adresler hex'tir ve her calistirmada degisir. new/delete ve
// dangling pointer: nullpointer.cpp bolum 2-3.
//
// 1. NEDEN new: BOYUT DERLEME ZAMANINDA BILINMIYOR
//    cin >> n;  -> boyut ancak burada, program calisirken (run time) belli
//                  olur.
//    Normal bir dizi (int arr[5];) stack'te durur. Derleyici fonksiyonun
//    stack yerlesimini program calismadan cizer; bu yuzden boyutun DERLEME
//    zamaninda bilinmesi gerekir. int arr[n]; standart C++'ta gecersizdir:
//    Visual Studio derleme hatasi verir. g++ bunu bir uzanti olarak kabul
//    eder ama -pedantic ile uyarir:
//
//      warning: ISO C++ forbids variable length array 'arr' [-Wvla]
//
//    Boyutu calisma zamaninda belli olan dizinin yeri de calisma zamaninda,
//    heap'ten istenir.
//
// 2. new int[n]: ARDISIK n OBJECT, TEK ADRES
//    int *p = new int[n];
//    Heap'te n tane int object'i YAN YANA olusturulur (n = 3 icin 12 bayt).
//    p'ye sadece ILK elemanin adresi yazilir.
//
//        isim   | adres        | deger
//        p      | stack        | 5000
//        p[0]   | 5000 (heap)  | ???
//        p[1]   | 5004 (heap)  | ???
//        p[2]   | 5008 (heap)  | ???
//
//    - Elemanlar baslatilmaz: Visual Studio Debug'da okunursa 0xCDCDCDCD
//      (-842150451) gorulur. new int[n]() yazilsa hepsi 0 ile baslardi.
//      Burada ilk dongu hepsini doldurdugu icin sorun yok.
//    - p'nin tipi int*: tek bir int'in adresi. "Kac eleman var" bilgisini
//      tasimaz. Boyut n degiskeninde ayrica tutulmak zorunda. Bu yuzden
//      diziyi tek seferde toplayan ya da basan hazir bir islem yoktur;
//      gezme isini donguyle sen yaparsin.
//
// 3. p[i] = *(p + i)
//    p[i]: p'den i ELEMAN ileri git, oradaki object. p + i adrese i degil
//    i * sizeof(int) = i * 4 bayt ekler; pointer aritmetigi tipe bakar.
//    p[1] -> 5000 + 1*4 = 5004. Test: &p[1] == p + 1 -> 1 (true).
//
//    Dongu sinirlari: gecerli indisler 0 .. n-1, kosul i < n. i <= n
//    yazilsaydi son turda p[n]'e, yani dizinin DISINA yazilirdi (buffer
//    overflow). Derleyici bunu yakalamaz; p sinir bilmez (bolum 2).
//
//    cin >> p[i]; girdi tamponundan SIRADAKI sayiyi alir. Kullanici n'den
//    fazla sayi yazarsa fazlasi diziye tasmaz; tamponda bekler, bu programda
//    hic okunmaz.
//
//    sum = 0 baslatilmasi sart: += cop bir degere eklenirdi.
//    Girdi 1 2 3: p = {1, 2, 3}, sum = 6.
//
// 4. delete[]: new[]'IN ESI
//    delete[] p;
//    new[] ile alinan blok delete[] ile iade edilir. new -> delete,
//    new[] -> delete[]; birini digerinin yerine kullanmak undefined
//    behavior'dir. Neden: new[] blogun kac elemanli oldugunu kendi
//    kayitlarinda tutar ve delete[] o kaydi kullanir; duz delete tek object
//    varsayar.
//    Visual Studio Debug blogun hemen onune ve arkasina 4 baytlik "nobetci"
//    alanlar (0xFDFDFDFD) koyar ve delete[] sirasinda kontrol eder. Bolum
//    3'teki overflow olmussa burada "HEAP CORRUPTION DETECTED" verir; yani
//    hata yazildigi yerde degil, iade aninda yakalanir.
//    delete[] p'den sonra p dangling kalir; program hemen bittigi icin
//    kullanilmiyor.
//
//    Tuzak ve modern C++: bu desenin butun isini (boyutu tutmak, sinir,
//    delete[]) std::vector<int> v(n); tek basina yapar. Gercek kodda dinamik
//    dizi icin new[] yerine vector yazilir.
//
// BEKLENEN CIKTI (n = 3, girdi 1 2 3):
//   Lutfen kac adet tamsayi icerecegini yaziniz: 3
//   1 2 3
//   Sum: 6
//
// COMPILE: g++ -std=c++17 -Wall -Wextra dynamicarray.cpp -o program
