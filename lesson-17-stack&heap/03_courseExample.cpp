#include <iostream>
using namespace std;


int main() {

	int x, y;
	int z = 10;

	int* p = new int(5);
	delete p;

	int w = 20;
	p = &w;
	cout << *p << endl;


	return 0;
}

// ============================================================
// KODUN ACIKLAMASI
// ============================================================
// SATIR: #include <iostream>
//   cout ve endl'in tanimli oldugu kutuphaneyi ekler.
//
// SATIR: using namespace std;
//   cout ve endl'i std:: yazmadan kullanmayi saglar.
//
// SATIR: int main() {
//   Programin giris noktasi. main'in stack frame'i acilir; asagidaki
//   butun yerel degiskenler (x, y, z, p, w) bu frame'in icinde yer alir.
//
// SATIR: int x, y;
//   Stack'te iki int (4 + 4 bayt). Baslatilmadi: icleri cop deger
//   (VS Debug'da CCCCCCCC). Kodda kullanilmiyorlar; sadece stack'te
//   yer kapladiklarini gostermek icin var. Derleyici "unused variable"
//   uyarisi verir.
//
// SATIR: int z = 10;
//   Stack'te bir int daha, 10 ile baslatildi. O da kullanilmiyor.
//
// SATIR: int* p = new int(5);
//   IKI ayri yer acilir:
//   - STACK: p icin 8 bayt (x64'te pointer boyutu).
//   - HEAP : isimsiz 4 baytlik kutu, icinde 5 (hocanin cizimindeki 1005).
//   new bu kutunun adresini dondurur; adres p'ye yazilir.
//
// SATIR: delete p;
//   HEAP'teki 5'in kutusu iade edilir (heap manager onu "bos" isaretler).
//   p'ye dokunulmaz: p hala stack'te ve hala eski adresi tutar.
//   Bu anda p bir dangling pointer; *p okumak undefined behavior olurdu.
//
// SATIR: int w = 20;
//   Stack'te yeni bir int, 20 ile baslatildi.
//
// SATIR: p = &w;
//   Retargeting: p'nin ICINE w'nun adresi yazilir, eski heap adresi
//   ezilir. Silme yok, sadece uzerine yazma. Siralama dogru: heap kutusu
//   once iade edildi, sonra anahtar baska yere cevrildi (ters sira = leak).
//   Artik p STACK'teki bir kutuyu gosteriyor: bundan sonra delete p YASAK.
//
// SATIR: cout << *p << endl;
//   p'nin gosterdigi adrese gidip degeri okur: w'nun degeri, 20.
//
// SATIR: return 0;
//   Programin basariyla bittigini isletim sistemine bildirir.
//
// SATIR: }
//   main'in stack frame'i kalkar: x, y, z, p, w hepsi ayni anda olur.
//   w'yu temizleyen bu }; delete degil. Heap'te bekleyen bir sey yok,
//   cunku 5'in kutusu zaten iade edilmisti: leak yok.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra retarget.cpp -o program
