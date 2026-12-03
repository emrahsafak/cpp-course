#include <iostream>
#include <vector>
#include <memory>
using namespace std;

// =====================================================================
// 0. HARITA
// =====================================================================
// Bolumler:
//   1. Temel kavram ciftleri                          [CEKIRDEK]
//   2. Programin bellek haritasi (4 bolge)            [ANLA]
//   3. Stack nasil calisir: stack frame ve LIFO       [CEKIRDEK]
//   4. Heap nasil calisir: new, delete, heap manager  [CEKIRDEK]
//   5. Ayni fonksiyonda ikisi birden                  [CEKIRDEK]
//   6. Uc klasik hata: leak, dangling, &local         [CEKIRDEK]
//   7. Neden iki bolge var? Hiz ve maliyet            [ANLA]
//   8. Stack'in siniri: stack overflow                [ANLA]
//   9. Hangisini ne zaman kullanirim?                 [CEKIRDEK]
//  10. Modern C++ ve C# karsilastirmasi               [ANLA]
//  11. Sayilar ve platform detaylari                  [REFERANS]
//
// Okuma rotasi:
//   1. gecis (kod yazmaya yeter, burada durabilirsin): 1 -> 3 -> 4 -> 5 -> 6 -> 9
//   2. gecis (nedenini anlamak icin): 2 -> 7 -> 8 -> 10
//   Asla ezberlenmez: 11 (gerektiginde acilir)
//
// Her seyi unutursan bu uc cumle kalsin:
//   - Stack'teki her sey } gelince kendiliginden olur; heap'teki sen
//     delete diyene kadar yasar.
//   - Pointer da stack'te duran normal bir degiskendir; olen anahtardir,
//     kutu degil.
//   - Her new'in tam olarak bir delete'i olmali (ve en iyisi bunu
//     vector / unique_ptr'a birakmak).
//
// Takildiginda: okumayi birak, 5 satirlik bir kod yaz, adresleri bas,
// derleyicinin uyarisini oku.
//
// Bu klasordeki diger dosyalar:
//   02_lifeCycle.cpp       pointer'in yasam dongusu: delete / nullptr /
//                          p = &w / } hangi bolgeye dokunur (bu dosyanin devami)
//   03_courseExample.cpp   hocanin VS demosu (S ve H kutulari) -> bkz. 4.1
//   04_stack&heapExam.cpp  sinav: hangi degisken nerede -> bkz. 5.1
// Onceki bolumler: pointer temeli 15/00a, new/delete 16/00a, fonksiyondan
// pointer 16/00b, bellek hatalarinin tamami 16/00c.

// =====================================================================
// 1. TEMEL KAVRAM CIFTLERI  [CEKIRDEK]
// =====================================================================
// Bu konu dort cift kavram uzerine kurulu. Biri bulaniksa gerisi oturmaz.
//
// scope  <->  lifetime
//   scope   : bir ISMIN kodda gecerli oldugu alan ({ } arasi).
//   lifetime: bir KUTUNUN bellekte gercekten var oldugu sure.
//   Stack degiskeninde ikisi cakisir. Heap kutusunda cakismaz: kutunun
//   ismi yok, scope'u yok, ama lifetime'i var.
//
// automatic storage  <->  dynamic storage
//   automatic: omru scope'a bagli (int a = 5;). Stack'te durur.
//   dynamic  : omru delete'e bagli (new int(5)). Heap'te durur.
//
// compile time  <->  run time
//   compile time: derleyici "bu fonksiyona kac bayt stack lazim" diye
//                 plani cikarir. Isimler konuma cevrilir.
//   run time    : program calisir; gercek adresler, heap'ten ne kadar
//                 istenecegi (or. kullanicidan gelen n) burada belli olur.
//
// pointer  <->  pointee
//   pointer: adresi tutan degisken (anahtar). Kendisi genelde stack'te.
//   pointee: o adresteki kutu (depo). new ile alindiysa heap'te.

// =====================================================================
// 2. PROGRAMIN BELLEK HARITASI  [ANLA]
// =====================================================================
// Kursta "iki ana bolge" deniyor: stack ve heap. Bu, kodla ugrastigin
// iki bolge oldugu icin dogru bir sadelestirme. Gercekte isletim sistemi
// calisan programa (process) dort bolgeli bir sanal adres alani verir:
//
//   yuksek adres
//   +---------------------------+
//   | STACK                     |  yerel degiskenler, fonksiyon cagrilari
//   |   (asagi dogru buyur)     |  otomatik, kucuk (MB mertebesi)
//   |                           |
//   |   ... bos alan ...        |
//   |                           |
//   |   (yukari dogru buyur)    |
//   | HEAP                      |  new ile alinan kutular
//   +---------------------------+  manuel, buyuk (GB mertebesi)
//   | DATA / BSS                |  global ve static degiskenler
//   +---------------------------+  program boyunca yasar
//   | TEXT (CODE)               |  derlenmis makine kodu, salt okunur
//   +---------------------------+
//   dusuk adres
//
// - TEXT: senin fonksiyonlarinin makine kodu. Degistirilemez.
// - DATA/BSS: global ve static degiskenler. main'den once olusur,
//   program bitene kadar yasar. Baslatilmayanlar otomatik 0 olur
//   (stack'teki yerellerin aksine; HEAP_LAB: CC sadece stack'te).
// - HEAP ve STACK: bu notun konusu.
// - Cizimdeki yon (stack asagi, heap yukari) x86-64'te Windows ve
//   Linux icin gecerli olan klasik duzendir. Standart C++ bunu
//   garanti etmez; adresler ASLR yuzunden her calistirmada degisir.
// Fizik benzetmesi: hepsi ayni RAM; "bolge" fiziksel bir ayrim degil,
// isletim sisteminin sanal adres alanini nasil boldugu.

namespace harita {
    int globalSayac = 0;            // DATA/BSS

    void demo()
    {
        cout << "--- 2. Bellek haritasi ---" << endl;
        static int statikDeger = 0; // DATA/BSS (static: program boyu yasar)
        int yerel = 1;              // STACK
        int* kutu = new int(2);     // kutu: STACK, *kutu: HEAP

        cout << "global  (DATA) : " << &globalSayac << endl;
        cout << "static  (DATA) : " << &statikDeger << endl;
        cout << "heap kutusu    : " << kutu << endl;
        cout << "yerel  (STACK) : " << &yerel << endl;
        cout << "pointer(STACK) : " << &kutu << endl;
        // Ciktida yerel ve &kutu birbirine cok yakin cikar (ayni stack
        // frame). Heap ve DATA adresleri farkli bolgelerde gorunur.

        delete kutu;
        kutu = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 3. STACK NASIL CALISIR: STACK FRAME VE LIFO  [CEKIRDEK]
// =====================================================================
// Stack = tabak yigini. En son konan en once kalkar: LIFO
// (Last In, First Out).
//
// Bir fonksiyon CAGRILDIGINDA stack'in tepesine onun icin bir blok
// eklenir: STACK FRAME. Icinde:
//   - parametreler (kopyalanmis argumanlar)
//   - yerel degiskenler
//   - geri donus adresi (is bitince hangi satira donulecegi)
// Fonksiyon BITTIGINDE ( } ya da return ) o frame bir anda kalkar.
// Icindeki her sey ayni anda olur. Ayri ayri silinmez.
//
// Nasil bu kadar ucuz? CPU'da "stack pointer" (x64'te RSP) adli bir
// register stack'in tepesini gosterir. Frame acmak = RSP'yi frame boyu
// kadar kaydirmak. Kapatmak = geri kaydirmak. Tek islem. Arama yok,
// kayit defteri yok. Frame'in boyutu compile time'da bellidir.
//
// Onemli: frame kalktiginda baytlar SILINMEZ (sifirlanmaz). Sadece
// "bos" sayilir ve bir sonraki cagri ayni yeri kullanir. Garbage value
// buradan gelir.
//
// Kursun foo() ornegi:
//   void foo() { int x = 10; cout << x; }  // x burada silinir
//   main -> foo() cagrisi:
//
//   foo calisirken        foo bitince
//   +-------------+       +-------------+
//   | foo: x = 10 | <-RSP |             |
//   +-------------+       +-------------+
//   | main        |       | main        | <-RSP
//   +-------------+       +-------------+
//
// Call stack: o anda acik olan butun frame'lerin yigini. Visual Studio
// "Call Stack" penceresi tam olarak bunu gosterir: kim kimi cagirdi.

namespace stackcalisir {
    void ic(int derinlik)
    {
        int yerel = derinlik;
        cout << "  derinlik " << yerel << ", yerel'in adresi: " << &yerel << endl;
        if (derinlik < 3)
        {
            ic(derinlik + 1);   // yeni frame, eskisinin USTUNE
        }
        // buraya donuldugunde ustteki frame coktan kalkmistir
    }

    void demo()
    {
        cout << "--- 3. Stack frame ---" << endl;
        ic(1);
        // Her derinlikte yerel'in adresi oncekinden biraz farkli (x64'te
        // genelde daha DUSUK): her cagri yeni bir frame aciyor.
        // Ayni isimli "yerel" uc ayri kutu; her biri kendi frame'inde.
        cout << endl;
    }
}

// =====================================================================
// 4. HEAP NASIL CALISIR: NEW, DELETE, HEAP MANAGER  [CEKIRDEK]
// =====================================================================
// Heap = buyuk, sirasiz bir depo alani. Kutular istendigi zaman
// istendigi boyutta alinir, istendigi sirayla iade edilir.
//
// new int(20) adim adim:
//   1. Program HEAP MANAGER'a (heap yoneticisi; C++ calisma kutuphanesi +
//      isletim sistemi) "4 bayt lazim" der.
//   2. Heap manager kaydina bakar, uygun bos bir yer bulur, onu "dolu"
//      diye isaretler (HEAP_LAB'daki blok basligi, #250 sira no).
//   3. Kutuya 20 yazilir. Kutunun ISMI yoktur, sadece ADRESI vardir.
//   4. new bu adresi dondurur; sen onu bir pointer'a yazarsin.
//
// delete p adim adim:
//   1. Heap manager'a "p'deki adresteki blok bos" denir.
//   2. Kayit "bos" olarak guncellenir; yer baskasina verilebilir.
//   3. p DEGISMEZ. Hala eski adresi tutar (dangling). Bu yuzden
//      ardindan p = nullptr;
//
// Kursun bar() ornegi:
//   void bar() {
//       int* p = new int(20);   // p: STACK (8 bayt), 20: HEAP (4 bayt)
//       cout << *p;
//       delete p;               // heap kutusu iade
//   }                           // p (stack) burada olur
//
// Kurallar:
//   new        -> delete
//   new[]      -> delete[]
//   Her new'e tam olarak BIR delete. Iki kez delete = double delete (UB).
//   Stack adresini (&x) asla delete etme; o kutu heap'ten gelmedi.
//
// Neden heap var? Uc sebep:
//   a) Boyut run time'da belli olur: new int[n] (n kullanicidan gelir).
//      Stack frame'in boyutu compile time'da sabit olmak zorunda.
//   b) Omur fonksiyonu asmali: veri, onu olusturan fonksiyon bittikten
//      sonra da yasamali (oyunda dusman nesnesi, spawn fonksiyonu bitse
//      de sahnede kalmali).
//   c) Boyut buyuk: stack birkac MB; heap GB'larca olabilir.
//
// 4.1 Hocanin VS demosu (03_courseExample.cpp):
//   int x, y; int z = 10;
//   int* p = new int(5);   // S kutusuna p, H kutusuna 5 (adres 1005)
//   delete p;              // "1005 nolu heap bellek bosa cikti"
//   int w = 20;
//   p = &w;                // p artik stack'teki w'yu gosteriyor
// Hocanin vurguladigi nokta: POINTER ICIN DE STACK'TE YER AYRILIR.
// Cizimde S kutusunda x, y, z, p, w; H kutusunda sadece 5.
//
// TAKILDIGIN YER: "p = nullptr; stack memory'yi mi temizliyor?"
// OTURTAN: hayir, hicbir bellek iade edilmez. p'nin KUTUSU stack'te
//   aynen durur (8 bayt); sadece icine yazilan deger 0 olur.
//     delete p     -> HEAP'teki kutuyu iade eder
//     p = nullptr  -> p'nin ICERIGINI sifirlar
//     }            -> STACK'teki p'nin kendisini kaldirir
// Ayrintisi ve farkli siralamalar: 02_lifeCycle.cpp.

namespace heapcalisir {
    void bar()
    {
        int* p = new int(20);
        cout << "  p'nin gosterdigi deger: " << *p << endl;
        cout << "  p'nin kendi adresi (STACK): " << &p << endl;
        cout << "  p'nin tuttugu adres (HEAP): " << p << endl;
        delete p;
        p = nullptr;
    }

    void demo()
    {
        cout << "--- 4. Heap ---" << endl;
        bar();

        int n = 4;                       // run time'da belli olan boyut
        int* dizi = new int[n]();        // () -> hepsi 0
        for (int i = 0; i < n; i++)
        {
            dizi[i] = i * 10;
        }
        cout << "  dinamik dizi: ";
        for (int i = 0; i < n; i++)
        {
            cout << dizi[i] << " ";
        }
        cout << endl;
        delete[] dizi;                   // new[] -> delete[]
        dizi = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 5. AYNI FONKSIYONDA IKISI BIRDEN  [CEKIRDEK]
// =====================================================================
//   void f() {
//       int a = 5;
//       int* b = new int(7);
//   }
//
//   Ne      Nerede   } gelince
//   a       STACK    olur (automatic)
//   b       STACK    olur (b de siradan bir yerel degisken)
//   *b (7)  HEAP     KALIR (dynamic; delete gelmedi)
//
// Sira:
//   1. f cagrilir -> stack frame acilir (a ve b icin yer).
//   2. a = 5 yazilir.
//   3. new int(7): heap manager bir blok verir, "dolu" isaretler, 7 yazar.
//   4. Adres b'ye yazilir.
//   5. } -> frame kalkar, a ve b olur.
//   6. 7 ayni adreste durur. Heap manager onu "dolu" biliyor; programda
//      adresini tutan hicbir degisken yok -> MEMORY LEAK.
//
// Scope isimleri yonetir; 7'nin ismi olmadigi icin } ona dokunmaz.
// Kutunun hangi satirda yazildigi degil, NASIL olusturuldugu belirler.
//
// Bu bolum sohbette uc soruyla oturdu (senin ifadenle: "guzel farkindalik
// yaratti"):
//
// TAKILDIGIN YER 1: "Yani pointer olmuyor, adres oluyor?"
// OTURTAN: b'NIN KENDISI pointer. "Pointer" ile "adresi tutan degisken"
//   ayni seyin iki adi. Olen pointer'in kendisi; olmeyen gosterdigi kutu.
//
// TAKILDIGIN YER 2: "7 de scope'un icinde, neden olmuyor?"
// OTURTAN: scope ISIMLERI yonetir. new isimsiz bir kutu acar; }'in
//   silebilecegi bir isim yok. automatic storage (omru scope'a bagli)
//   vs dynamic storage (omru delete'e bagli).
//
// TAKILDIGIN YER 3: "7 ayni adreste, sadece DERLEYICI artik bilemez mi?"
// OTURTAN: derleyici calisma aninda ortada yok. Adresi kaybeden PROGRAM:
//   hicbir degisken onu tutmuyor. Heap manager ise blogu hala "dolu"
//   biliyor (HEAP_LAB'daki #250 kaydi) ve baskasina vermiyor.
//   Leak'in ozu: heap manager "dolu" der, program "nerede bilmiyorum" der.
//
// 5.1 Sinav (04_stack&heapExam.cpp): hangi degisken nerede?
//   int a = 10; float b = 5.5; int* ptr1 = new int(20);
//   char c = 'X'; double* ptr2 = new double(7.8);
//   Cevap: a, b, c, ptr1, ptr2 STACK'te; *ptr1 ve *ptr2 HEAP'te.
//   ad      bolge   bayt
//   ptr1    STACK   8      <- pointer (adres)
//   *ptr1   HEAP    4      <- gosterdigi int
//   ptr2    STACK   8      <- pointer (adres)
//   *ptr2   HEAP    8      <- gosterdigi double (8 olmasi tesaduf)
//   (Pointer neden hep 8: 15/00a, bolum 7.)

namespace ikisibirden {
    // Dogru versiyon 1: fonksiyon icinde iade
    void temiz()
    {
        int a = 5;
        int* b = new int(7);
        cout << "  temiz(): a = " << a << ", *b = " << *b << endl;
        delete b;            // } gelmeden iade
        b = nullptr;
    }

    // Dogru versiyon 2: anahtari disari ver (ownership devri)
    int* anahtarVer()
    {
        int* b = new int(7);
        return b;            // adres KOPYALANIP disari cikar; b olur
    }

    void demo()
    {
        cout << "--- 5. Stack + heap ayni fonksiyonda ---" << endl;
        temiz();
        int* alinan = anahtarVer();   // anahtar artik main tarafinda
        cout << "  anahtarVer() sonrasi *alinan = " << *alinan << endl;
        delete alinan;                // anahtari alan iade eder
        alinan = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 6. UC KLASIK HATA, STACK/HEAP GOZUYLE  [CEKIRDEK]
// =====================================================================
// Bellek hatalarinin tamami 16/00c'de. Burada sadece her birinin hangi
// BOLGEDE ne oldugu:
//   hata              stack'te olan              heap'te olan
//   leak              anahtar (p) } ile oldu      kutu "dolu" kaldi
//   use-after-free    p eski adresi tutuyor       kutu iade edildi
//   return &yerel     kutu frame ile oldu         (heap yok)
// Kursun cizimindeki pembe karalamalar leak: her bar() cagrisi heap'te
// yeni bir "olu" blok birakir.
// Ortak soru, her pointer satirinda: "Bu adresin gosterdigi kutu su an
// yasiyor mu, ve onu kim iade edecek?"

// =====================================================================
// 7. NEDEN IKI BOLGE VAR? HIZ VE MALIYET  [ANLA]
// =====================================================================
//                    STACK                       HEAP
// Ayirma            RSP'yi kaydir (tek islem)    heap manager bos yer arar
// Iade              RSP'yi geri al               kayit guncellenir
// Boyut ne zaman    compile time                 run time
// Toplam alan       kucuk (MB)                   buyuk (GB)
// Omur              scope'a bagli                delete'e bagli
// Kim yonetir       derleyici (otomatik)         sen (manuel)
// Duzen             LIFO, bitisik                sirasiz, daginik
// Cache dostu mu    cok (hep ayni sicak bolge)   daha az (daginik)
//
// Heap'in iki gizli maliyeti:
// - Arama: new her cagrida uygun bos blok aranir. Oyunda her karede
//   binlerce new/delete fark edilir bir yavaslama yaratir. Oyun
//   motorlarinin "object pool" kullanmasinin sebebi bu: nesneleri bir
//   kez alip tekrar tekrar kullanmak.
// - Fragmentation (parcalanma): farkli boyutlarda alip farkli sirayla
//   iade edince heap'te kucuk kucuk bosluklar kalir. Toplamda yer olsa
//   bile buyuk bir blok icin tek parca bos yer bulunamayabilir.
//   Benzetme: otoparkta toplam 5 bos yer var ama hepsi ayri ayri; otobus
//   park edemiyor.
//
// Sonuc: varsayilan tercih STACK. Heap'e sadece 4. bolumdeki uc sebepten
// biri varsa gidilir.

// =====================================================================
// 8. STACK'IN SINIRI: STACK OVERFLOW  [ANLA]
// =====================================================================
// Stack kucuktur (Windows/MSVC varsayilani 1 MB). Dolarsa program
// coker: STACK OVERFLOW. Iki tipik sebep:
//
// 8.1 Cok buyuk yerel dizi:
//   void f() { int dev[10000000]; }   // 40 MB -> 1 MB'lik stack'e sigmaz
//   Cozum: heap'e al: vector<int> dev(10000000);
//
// 8.2 Bitmeyen (ya da cok derin) recursion:
//   void sonsuz() { sonsuz(); }       // her cagri yeni frame, hic kalkmaz
//   VS: "Stack overflow" exception (0xC00000FD).
//
// Bu demo programda calistirilmaz; cokme garantili oldugu icin sadece
// yorumda. Siteye adini veren hata: stackoverflow.com.

// =====================================================================
// 9. HANGISINI NE ZAMAN KULLANIRIM?  [CEKIRDEK]
// =====================================================================
// Karar sirasi:
//   1. Boyut compile time'da belli, kucuk, ve veri bu fonksiyonla
//      birlikte olebilir mi?  -> STACK (int x; int arr[10];)
//   2. Boyut run time'da mi belli ya da buyuk mu?
//                             -> vector (icini heap'te tutar, iadeyi
//                                kendisi yapar)
//   3. Tek bir nesne fonksiyondan uzun mu yasamali?
//                             -> unique_ptr (Checkpoint 5'te detayli)
//   4. Ham new/delete         -> sadece ogrenirken ve ozel durumlarda.
//
// Tek cumle: stack varsayilan, heap gerektiginde, ham new/delete en son.

// =====================================================================
// 10. MODERN C++ VE C# KARSILASTIRMASI  [ANLA]
// =====================================================================
// 10.1 vector ve unique_ptr: heap'i kullanir ama delete'i sen yazmazsin.
// Nesnenin kendisi stack'te durur, icindeki veri heap'te. Nesne }
// ile olurken kendi heap kutusunu iade eder. Bu desenin adi RAII
// (Resource Acquisition Is Initialization: kaynagi alan nesne, olurken
// geri verir). Detayi Checkpoint 5'te; burada sadece goruntusu.
//
// 10.2 C# ile fark:
//   C#: class nesneleri (new GameObject) heap'te; struct ve yerel int'ler
//       stack'te. Iade isini GARBAGE COLLECTOR yapar: referansi kalmayan
//       nesneyi zamani gelince toplar. Leak'e karsi korur ama ne zaman
//       calisacagini sen secemezsin (Unity'deki GC spike'lari).
//   C++: garbage collector yok. Iade ya sen (delete) ya da RAII nesnesi
//       (vector, unique_ptr) tarafindan, TAM olarak } aninda yapilir.
//       Deterministik: ne zaman olacagi kesin bellidir.

namespace modern {
    void demo()
    {
        cout << "--- 10. Modern C++ ---" << endl;
        int n = 5;
        vector<int> v(n);                 // v: STACK, 5 int: HEAP
        for (int i = 0; i < n; i++)
        {
            v[i] = i * i;
        }
        cout << "  vector: ";
        for (int x : v)
        {
            cout << x << " ";
        }
        cout << endl;

        unique_ptr<int> u = make_unique<int>(42);   // u: STACK, 42: HEAP
        cout << "  unique_ptr: " << *u << endl;
        cout << "  delete yazilmadi; v ve u } aninda kendi heap kutularini iade eder" << endl;
        cout << endl;
    }   // <- burada iki heap kutusu da otomatik iade edilir
}

// =====================================================================
// 11. SAYILAR VE PLATFORM DETAYLARI  [REFERANS]
// =====================================================================
// !! Bu bolum ezberlenmez. Ne ise yarar: "bu ne kadar buyuk / neden
// cokuyor" sorusunda acilir. Akilda kalmasi gereken tek kural: stack
// MB'lar, heap GB'lar mertebesinde.
//
// Varsayilan stack boyutu (ana thread):
//   Windows / MSVC : 1 MB  (Proje Ozellikleri > Linker > System >
//                          Stack Reserve Size ile degisir)
//   Linux          : genelde 8 MB (ulimit -s)
// Heap: pratikte fiziksel RAM + sanal bellek kadar.
// x64'te pointer boyutu: 8 bayt. int: 4 bayt.
// Stack yonu: x86-64'te asagi (dusuk adrese) dogru buyur.
// VS Debug boyalari (HEAP_LAB):
//   CC stack baslatilmamis | CD heap new, yazilmamis
//   FD heap blogu sinir nobetcisi | DD heap delete edilmis
//   0x8123 delete sonrasi pointer'a yazilan deger
// Ilgili hata kodlari:
//   0xC00000FD  stack overflow (Windows)
//   0xC0000005  access violation (gecersiz adres okuma/yazma)
//   C4172 (MSVC) / -Wreturn-local-addr (g++): yerel degiskenin adresi
//   donduruluyor

// =====================================================================
// main: her bolumun demosunu sirayla calistirir
// =====================================================================
int main()
{
    harita::demo();
    stackcalisir::demo();
    heapcalisir::demo();
    ikisibirden::demo();
    modern::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra stackheap.cpp -o program
