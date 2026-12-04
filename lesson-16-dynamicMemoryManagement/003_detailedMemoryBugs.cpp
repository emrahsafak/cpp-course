#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

// =====================================================================
// 0. HARITA
// =====================================================================
// Bu dosya: bellek hatalarinin hepsi, Visual Studio'nun onlari nasil
// yakaladigi ve senin HEAP_LAB deneylerin. new/delete temeli 03'te,
// return &yerel 04'te.
//
// Bolumler:
//   1. Hata haritasi: hepsi tek tabloda                 [CEKIRDEK]
//   2. Memory leak                                      [CEKIRDEK]
//   3. Dangling pointer ve use-after-free (0x8123)      [CEKIRDEK]
//   4. Double delete                                    [CEKIRDEK]
//   5. new[] / delete karisikligi                       [CEKIRDEK]
//   6. Baslatilmamis bellek: CC ve CD                   [ANLA]
//   7. Overflow / underflow ve debug heap nobetcileri   [ANLA]
//   8. Yan deney: cin tamponu (tasma DEGIL)             [ANLA]
//   9. Debug vs Release: neden Debug'da yakalaniyor?    [ANLA]
//  10. Korunma kurallari ve modern araclar              [CEKIRDEK]
//  11. Bellek boyalari ve hata kodlari                  [REFERANS]
//  12. HEAP_LAB: deneylerin calisan programi            [ANLA]
//
// Okuma rotasi:
//   1. gecis: 1 -> 2 -> 3 -> 4 -> 5 -> 10
//   2. gecis: 6 -> 7 -> 8 -> 9 -> 12 (kendin calistir)
//   Asla ezberlenmez: 11
//
// Her seyi unutursan bu uc cumle kalsin:
//   - Her pointer satirinda sor: "gosterdigi kutu YASIYOR mu ve BENIM mi?"
//   - Bellek hatalarinin cogu derlenir ve aninda cokmez; cokmeyen
//     program dogru demek degil.
//   - CC, CD, FD, DD, 0x8123 gordugunde: sahibi olmadigin ya da
//     baslatmadigin bellege dokunuyorsun.
//
// Bu dosyada tehlikeli satirlar YORUM halinde. Kendin denemek istersen
// tek tek ac, Visual Studio Debug x64'te calistir, sonra geri kapat.
// Deneylerin tam programi bolum 12'de: main'deki HEAP_LAB_CALISTIR'i
// true yap.
//
// Ders notu -> bu dosya:
//   lesson-16-.../04_dynamicArray.cpp  -> 5, 7
//   (Hatalar kursta parca parca geciyor; burada toplu.)

// =====================================================================
// 1. HATA HARITASI  [CEKIRDEK]
// =====================================================================
//   hata                   ne demek                          bolum
//   memory leak            new kutusunun son adresi kayboldu  2
//   dangling pointer       olmus kutuyu gosteren pointer      3
//   use-after-free         dangling pointer'i kullanmak       3
//   double delete          ayni kutuyu iki kez iade etmek     4
//   delete / delete[] hata new[] ile delete karismasi         5
//   stack adresi delete    &x'i delete etmek                  03, bolum 7
//   return &yerel          olecek kutunun adresini vermek     04, bolum 3
//   baslatilmamis okuma    yazilmamis kutuyu okumak           6
//   overflow / underflow   dizinin disina yazmak              7
//
// Ortak nokta: hepsi DERLENIR. Derleyici "kurallara uy" der ama seni
// fiziksel olarak durdurmaz. Sonuc undefined behavior: cokme, yanlis
// deger, ya da en kotusu "calisiyormus gibi gorunme".

// =====================================================================
// 2. MEMORY LEAK  [CEKIRDEK]
// =====================================================================
//   void sizdir() {
//       int* p = new int(20);
//   }   // p olur, 20 heap'te kalir
//
// Heap manager kutuyu hala "dolu" bilir, ama programda adresini tutan
// hicbir degisken kalmadi. Kutu hem kullanilamaz hem yer kaplar.
// (06'daki 9 adimlik hikaye, ve insights'taki "farkindalik" anin.)
//
// Leak'e giden yollar:
//   - delete unutmak
//   - pointer'i delete'ten once baska yere cevirmek (p = &w;)
//   - return *b ya da void ile anahtari disari vermemek (04, bolum 5)
//   - return'den once p = NULL (04, bolum 6)
//
// Program kapaninca isletim sistemi her seyi geri alir. Tehlike uzun
// calisan programlarda: oyun dongusunde her karede bir leak = bellek
// yavas yavas dolar.

// =====================================================================
// 3. DANGLING POINTER VE USE-AFTER-FREE  [CEKIRDEK]
// =====================================================================
//   int* p = new int(5);
//   delete p;
//   // cout << *p;    USE-AFTER-FREE
//
// delete p kutuyu iade eder, p'ye dokunmaz: p hala eski adresi tutar
// (dangling). *p ile oraya gitmek = use-after-free.
//
// SENIN DENEYIN (video 79, hocadan once kesfettin):
//   delete p; cout << *p;
//   VS: "read access violation, p was 0x8123"
// VS Debug (/sdl acikken) delete'ten sonra pointer'a bilerek 0x8123
// yazar; boylece use-after-free sessizce eski veriyi okumak yerine
// ANINDA coker. Standart C++ degil; baska ortamda 5, cop ya da baskasinin
// verisi cikabilir.
//
// Neden baskasinin verisi? 03'teki deneyin: delete'ten sonraki new AYNI
// blogu geri verdi. Eski pointer'la yazarsan yeni sahibin verisini
// bozarsin.
//
// Iki pointer tek kutu (07'de detayli):
//   int* a = new int(9); int* b = a;
//   delete a; a = nullptr;   // b hala dangling!
//
// Korunma: delete'ten hemen sonra p = nullptr; ve if (p != nullptr).

// =====================================================================
// 4. DOUBLE DELETE  [CEKIRDEK]
// =====================================================================
//   int* p = new int(3);
//   delete p;
//   // delete p;      ayni kutu ikinci kez: UB, heap manager'in kaydi bozulur
//
// Cozum yine nullptr: delete nullptr hicbir sey yapmaz.
//   delete p; p = nullptr; delete p;   // zararsiz

namespace cifte {
    void demo()
    {
        cout << "--- 4. Double delete'e karsi nullptr ---" << endl;
        int* p = new int(3);
        delete p;
        p = nullptr;
        delete p;          // nullptr: guvenli, bir sey yapmaz
        cout << "  ikinci delete zararsizdi (p nullptr'di)" << endl;
        cout << endl;
    }
}

// =====================================================================
// 5. NEW[] / DELETE KARISIKLIGI  [CEKIRDEK]
// =====================================================================
//   int* p = new int[5];
//   // delete p;      YANLIS: new[] ile alinan delete[] ile iade edilir
//   delete[] p;       DOGRU
// Neden ayri? new[] her eleman icin is yapar (ileride: her nesnenin
// destructor'i). delete[] hepsini geri alir; duz delete sadece tek bir
// nesne varsayar. int'te "calisiyor gibi" gorunebilir; yine de UB.

// =====================================================================
// 6. BASLATILMAMIS BELLEK: CC VE CD  [ANLA]
// =====================================================================
//   int x;              // stack, baslatilmamis -> VS Debug: CCCCCCCC (-858993460)
//   int* p = new int[3];// heap, baslatilmamis -> VS Debug: CDCDCDCD (-842150451)
//
// HEAP_LAB DENEY 1 (gercek cikti):
//   bos[0] = -842150451   (hex: CDCDCDCD)
//   bos[1] = -842150451   (hex: CDCDCDCD)
//   bos[2] = -842150451   (hex: CDCDCDCD)
//   sifir[0..2] = 0       (new int[3]() ile)
// VS kod analizi bunu program calismadan isaretledi:
//   C6001 "Using uninitialized memory 'bos'".
//
// Neden hex? Boyalar bayt bayt ayni desenle yazilir. Ondalikta anlamsiz
// bir negatif sayi gibi gorunur; hex'te CDCDCDCD olarak aninda taninir.

// =====================================================================
// 7. OVERFLOW / UNDERFLOW VE DEBUG HEAP NOBETCILERI  [ANLA]
// =====================================================================
// Dizinin DISINA yazmak = buffer overflow (tampon tasmasi):
//   overflow  : sona dogru  (p[n], p[n+1] ...). En yaygin: i <= n.
//   underflow : basa dogru  (p[-1] ...). Genelde indis hesabi hatasi.
//
// 7.1 Debug heap blogunun yapisi (new int[3], VS Debug x64):
//
//   [ blok basligi: boyut, sira no (#250), dosya/satir ... ]
//   [ FD FD FD FD ]          <- ON nobetci   (*(p - 1))
//   [ 1 ][ 2 ][ 3 ]          <- SENIN 12 baytin (p[0] .. p[2])
//   [ FD FD FD FD ]          <- ARKA nobetci (*(p + n))
//
// - Nobetciler FD ile dolu ("no man's land"). Neden 0 degil? 0 cok
//   yaygin bir deger; tasan veri 0 olsaydi fark edilmezdi.
// - delete[] cagrilinca VS IKI nobetciyi de kontrol eder.
//
// 7.2 HEAP_LAB DENEY 3 (okuma, secim 0 calistirmasi):
//   *(p + -2) : 250        (hex: FA)        <- blok sira no (#250)
//   *(p + -1) : -33686019  (hex: FDFDFDFD)  <- ON nobetci
//   *(p + 0..2): 1 2 3                       <- senin dizin
//   *(p + 3)  : -33686019  (hex: FDFDFDFD)  <- ARKA nobetci
//   *(p + 4)  : -572662307 (hex: DDDDDDDD)  <- delete edilmis bellek
//   *(p + 5..): duzensiz                     <- baska bloklarin kayitlari
// Her calistirmada SABIT: nobetcilerin yeri, 4 baytlik adim, #250.
// DEGISEN: adresler (ASLR) ve nobetcinin otesi.
// Ders: okuyabiliyor olman sahibi oldugun anlamina gelmez. Disarida 0
// gormek bile "guvenli" demek degil.
//
// 7.3 HEAP_LAB DENEY 4 (yazma):
//   Secim 1 (overflow):  *(p + n) = 99;  delete[] p;
//     HEAP CORRUPTION DETECTED: after Normal block (#250) at 0x...6B70.
//     CRT detected that the application wrote to memory after end of
//     heap buffer.
//   Secim 2 (underflow): *(p - 1) = 99;  delete[] p;
//     HEAP CORRUPTION DETECTED: before Normal block (#250) at 0x...6FD0.
//     CRT detected that the application wrote to memory before start of
//     heap buffer.
//
// Mesajin parcalari:
//   after / before  : hangi nobetci bozuldu (arka / on)
//   Normal block    : new ile alinmis siradan blok, yani senin dizin
//   (#250)          : kacinci bellek ayirma (blok basligindan okunur)
//   at 0x...        : blogun baslangici = ekrandaki p + 0 adresi
//
// PROGRAM NEREDE COKTU? (en onemli kisim)
//   1. Kod sorunsuz DERLENDI.
//   2. *(p + n) = 99 satiri CALISTI; cout bile 99 basti.
//   3. Coken satir delete[] p: VS blogu iade ederken nobetciyi kontrol
//      etti, FDFDFDFD yerine 00000063 buldu ve alarm caldi.
// Kurali cignedin -> nobetci bozuldu -> delete[] yakaladi. Cokusu yaratan
// yazma degil, VS'nin kontrolu.
//
//   // int* p = new int[3];
//   // p[3] = 99;        // overflow: hicbir sey olmaz (henuz)
//   // delete[] p;       // VS Debug: HEAP CORRUPTION DETECTED

// =====================================================================
// 8. YAN DENEY: CIN TAMPONU (TASMA DEGIL)  [ANLA]
// =====================================================================
// HEAP_LAB DENEY 2: n = 3 iken bilerek 5 sayi yazdin: 1 2 3 4 5.
//   Tamponda bekleyen 1. sayi: 4
//   Tamponda bekleyen 2. sayi: 5
// Fazla sayilar dizinin arkasina TASMADI. Enter'a basinca her sey girdi
// tamponuna (input buffer) girer; her cin >> x siradakini alir. Sonraki
// cin'ler klavyeyi BEKLEMEDEN tamponda kalanlari aldi.
// Market bandi benzetmesi: kim alirsa alsin, siradaki urun bandin
// basindakidir. Tamponu bosaltmak: cin.ignore(10000, '\n');
// Ders: cin, sen istemedikce dizine hicbir sey koymaz.

// =====================================================================
// 9. DEBUG VS RELEASE: NEDEN DEBUG'DA YAKALANIYOR?  [ANLA]
// =====================================================================
// CC/CD/FD/DD boyalari, 0x8123 ve nobetci kontrolu Microsoft'un Debug
// calisma kutuphanesinin (CRT debug heap) ozellikleri. Standart C++'in
// parcasi DEGIL.
// - Debug: hatayi oldugu yere YAKIN yakalar. Ogrenirken hep Debug'da calis.
// - Release: nobetci yok. Ayni overflow sessizce heap manager'in
//   kayitlarini bozar; program belki cok sonra, alakasiz bir new ya da
//   delete'te coker. Daha tehlikeli.
// - g++ ile ayni kod 0 ya da rastgele degerler gosterir.
// Hata penceresinde: Abort = durdur, Retry = debugger'da hatanin yerini
// incele, Ignore = devam (bozuk heap'le devam etmek tehlikeli).

// =====================================================================
// 10. KORUNMA KURALLARI VE MODERN ARACLAR  [CEKIRDEK]
// =====================================================================
// Ham pointer'la:
//   1. Her new -> tam bir delete; new[] -> delete[].
//   2. delete'ten hemen sonra p = nullptr.
//   3. Dereference'tan once if (p != nullptr).
//   4. Dongulerde i < n (i <= n degil).
//   5. new'den gelmeyen adresi delete etme.
//   6. Yerel degiskenin adresini dondurme.
//   7. Bir kutunun TEK sahibi olsun; digerleri sadece bakar.
//   8. Derleyici uyarilarini hata gibi oku.
//
// Modern C++ bu hatalarin cogunu yapilamaz hale getirir:
//   vector<int> v(n);  delete yok (leak yok), v.at(i) sinir kontrolu yapar
//                      ve tasmada exception firlatir (13. dersteki try/catch).
//   unique_ptr         tek sahip, otomatik delete (Checkpoint 5).

namespace modern {
    void demo()
    {
        cout << "--- 10. vector ile sinir kontrolu ---" << endl;
        vector<int> v(3);
        try
        {
            v.at(3) = 99;      // ham dizide sessiz overflow olurdu
        }
        catch (const out_of_range&)
        {
            cout << "  yakalandi: out_of_range (v.at(3), boyut 3)" << endl;
        }
        cout << "  v'nin delete'i yazilmadi; } aninda kendisi iade eder" << endl;
        cout << endl;
    }
}

// =====================================================================
// 11. BELLEK BOYALARI VE HATA KODLARI  [REFERANS]
// =====================================================================
// !! Ezberlenmez. Ne ise yarar: debugger'da ya da ciktida tuhaf bir sayi
// gordugunde acilir. Akilda kalacak tek kural: bu desenlerden birini
// gormek = sahibi olmadigin ya da baslatmadigin bellek.
//
// VS CRT debug heap (new / delete):
//   desen      nerede                                   int olarak
//   CCCCCCCC   stack: baslatilmamis yerel               -858993460
//   CDCDCDCD   heap: new ile alindi, yazilmadi          -842150451
//   FDFDFDFD   heap blogunun onu ve arkasi (nobetci)    -33686019
//   DDDDDDDD   heap: delete ile iade edildi             -572662307
//   0x8123     delete'ten sonra pointer'a yazilan deger (adres)
// Windows heap (daha alt katman, debugger takiliyken):
//   ABABABAB   HeapAlloc blogunun arkasindaki koruma
//   FEEEFEEE   HeapFree ile serbest birakilmis bellek
// Hatirlatma: CC/CD Clean (temiz), DD Dead (olu), FD Fence (cit).
//
// Hata kodlari:
//   0xC0000005  access violation (gecersiz adres okuma/yazma)
//   0xC00000FD  stack overflow
//   C4172 (MSVC) / -Wreturn-local-addr (g++)  yerel adres dondurme
//   C6001 (VS kod analizi)                    baslatilmamis bellek kullanimi
//   -Wfree-nonheap-object (g++)               heap olmayan nesneyi delete

// =====================================================================
// 12. HEAP_LAB: DENEYLERIN CALISAN PROGRAMI  [ANLA]
// =====================================================================
// Bolum 6, 7 ve 8'deki ciktilari ureten programin kendisi. Varsayilan
// olarak KAPALI, cunku bilerek undefined behavior yapiyor (dizinin
// disini okuyor, istersen disina yaziyor). Acmak icin main'deki
// HEAP_LAB_CALISTIR'i true yap. Sadece Visual Studio, Debug, x64'te
// anlamli: boyalar (CD, FD, DD) ve HEAP CORRUPTION penceresi oradadir.
// Onerilen girdi: n = 3, sayilar "1 2 3 4 5", sonra secim 0 / 1 / 2.
//
// yaz(): bir int'i hem ondalik hem hex basar. Boyalar bayt bayt ayni
// desen oldugu icin hex'te taninir (CDCDCDCD). (unsigned int) cast'i
// negatif sayinin bit desenini isaretsiz okur. hex / uppercase / dec
// cout'un kalici ayarlari; sonda dec'e donulur.

namespace heaplab {
    void yaz(const char* etiket, int deger)
    {
        cout << etiket << dec << deger
             << "   (hex: " << hex << uppercase << (unsigned int)deger << ")"
             << dec << endl;
    }

    void calistir()
    {
        // DENEY 1: baslatilmamis heap dizisi (bolum 6)
        cout << "=== DENEY 1: baslatilmamis heap dizisi ===" << endl;
        int* bos = new int[3];
        for (int i = 0; i < 3; i++)
        {
            cout << "bos[" << i << "] = ";
            yaz("", bos[i]);
        }
        delete[] bos;
        bos = nullptr;

        int* sifir = new int[3]();
        for (int i = 0; i < 3; i++)
        {
            cout << "sifir[" << i << "] = ";
            yaz("", sifir[i]);
        }
        delete[] sifir;
        sifir = nullptr;
        cout << endl;

        // DENEY 2: cin tamponu (bolum 8)
        cout << "=== DENEY 2: dizi ve cin tamponu ===" << endl;
        int n;
        cout << "Dizi kac eleman olsun? ";
        cin >> n;
        int* p = new int[n];
        cout << n << " sayi iste, ama bilerek " << n + 2
             << " sayi yaz (fazlasi tamponda kalacak): ";
        for (int i = 0; i < n; i++)
        {
            cin >> p[i];
        }
        int kalan1, kalan2;
        cin >> kalan1 >> kalan2;
        cout << "Tamponda bekleyen 1. sayi: " << kalan1 << endl;
        cout << "Tamponda bekleyen 2. sayi: " << kalan2 << endl;
        cout << endl;

        // DENEY 3: dizinin oncesi, ici ve sonrasi (bolum 7.2) -- UB okuma
        cout << "=== DENEY 3: dizinin oncesi, ici ve sonrasi ===" << endl;
        for (int i = -2; i < n + 6; i++)
        {
            if (i == 0)
            {
                cout << "----- dizi burada BASLIYOR -----" << endl;
            }
            if (i == n)
            {
                cout << "----- dizi burada BITTI -----" << endl;
            }
            cout << "*(p + " << i << ") adres " << (p + i) << " : ";
            yaz("", *(p + i));
        }
        cout << endl;

        // DENEY 4: dizinin disina yazmak (bolum 7.3) -- UB yazma
        cout << "=== DENEY 4: dizinin disina YAZMAK ===" << endl;
        cout << "1 = dizinin hemen ARKASINA 99 yaz (overflow), sonra delete[]" << endl;
        cout << "2 = dizinin hemen ONUNE 99 yaz (underflow), sonra delete[]" << endl;
        cout << "0 = normal sekilde delete[] yap" << endl;
        cout << "Secim: ";
        int secim;
        cin >> secim;
        if (secim == 1)
        {
            *(p + n) = 99;
            cout << "*(p + n) artik: ";
            yaz("", *(p + n));
            cout << "Simdi delete[] cagriliyor..." << endl;
        }
        else if (secim == 2)
        {
            *(p - 1) = 99;
            cout << "*(p - 1) artik: ";
            yaz("", *(p - 1));
            cout << "Simdi delete[] cagriliyor..." << endl;
        }
        delete[] p;          // VS Debug burada iki nobetciyi de kontrol eder
        p = nullptr;
        cout << "Program sorunsuz bitti." << endl;
    }
}

int main()
{
    cifte::demo();
    modern::demo();

    const bool HEAP_LAB_CALISTIR = false;   // deneyler icin true yap (bolum 12)
    if (HEAP_LAB_CALISTIR)
    {
        heaplab::calistir();
    }
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra 05_memory_bugs.cpp -o program
