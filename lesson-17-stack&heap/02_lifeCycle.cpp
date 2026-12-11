#include <iostream>
using namespace std;

// HARITA
// Konu: bir pointer'in hayati boyunca ne oldugu. Pointer STACK'te,
// gosterdigi kutu STACK'te ya da HEAP'te olabilir. delete, nullptr ve
// yeniden hedefleme (retargeting) bu iki bolgeden HANGISINE dokunur?
//
// Bolumler:
//   1. Uc islem, uc ayri etki
//   2. Dogru sira: once delete, sonra retarget (hocanin ornegi)
//   3. Ters sira: once retarget -> leak
//   4. Stack kutusunu delete etmek -> yasak
//   5. Ayni pointer'i bolgeler arasinda gezdirmek
//   6. Iki pointer, tek kutu -> biri delete edince digeri dangling
//   7. Guvenli kalip: delete + nullptr + kontrol
//   8. Iz surme alistirmasi
//
// Her bolumdeki ortak soru: "Bu pointer su an hangi BOLGEYI gosteriyor,
// o kutu YASIYOR mu, ve onu KIM iade edecek?"
//
// Takildiginda: okumayi birak, bir bolumun demosunu kendin yaz,
// her satirdan sonra p'yi ve *p'yi bas.

// =====================================================================
// 1. UC ISLEM, UC AYRI ETKI
// =====================================================================
// Bir pointer uzerinde yapilan uc islem, uc farkli seye dokunur:
//
//   islem          neye dokunur                  p'ye ne olur
//   delete p       p'nin GOSTERDIGI heap kutusu  standartta hicbir sey (eski adres
//                                                kalir); MSVC /sdl -> 0x8123 yazar
//   p = nullptr    p'nin ICERIGI                 icine 0 yazilir
//   p = &w         p'nin ICERIGI                 icine w'nun adresi yazilir
//   }              p'nin KENDISI (stack)         p yok olur
//
// - delete kutuyu iade eder, anahtari silmez.
// - nullptr ve &w hicbir bellegi iade etmez; sadece anahtarin uzerine
//   yeni bir sey yazar.
// - Stack'teki p'yi kaldiran tek sey } .
// - MSVC /sdl: delete'in operandi basit bir degiskense, derleyici delete'ten
//   sonra p'ye bilerek 0x8123 yazar. Amac: dangling kullanim sessizce
//   gecmesin, hemen coksun. Standart bunu sart kosmaz; g++'ta p eski
//   adresi tutar.
// Depo benzetmesi: delete = depoyu iade et. nullptr = anahtarin uzerine
// "gecersiz" yaz. p = &w = anahtari baska bir kapinin anahtariyla
// degistir. } = anahtarlik da gider.

// =====================================================================
// 2. DOGRU SIRA: ONCE DELETE, SONRA RETARGET
// =====================================================================
//   adim               STACK: p            HEAP: 5'in kutusu
//   new int(5)         0x1010              yasiyor
//   delete p           0x1010 (dangling)   iade edildi
//   p = &w             &w (stack adresi)   iade edildi
//   *p                 20                  -
// (Adres 16'nin kati: new, x64'te 16 bayt hizali (aligned) adres dondurur.)
// Heap kutusu, son anahtari kaybolmadan ONCE iade edildi: leak yok.

namespace dogrusira {
    void demo()
    {
        cout << "--- 2. Dogru sira ---" << endl;
        int* p = new int(5);
        cout << "  new sonrasi  : p = " << p << ", *p = " << *p << endl;
        delete p;
        cout << "  delete sonrasi: p hala = " << p << " (dangling; VS /sdl acikken 0x8123)" << endl;
        // Not: delete edilmis pointer'in DEGERINI basmak implementation-defined,
        // *p ile dereference etmek ise undefined behavior.
        int w = 20;
        p = &w;
        cout << "  p = &w sonrasi: p = " << p << ", *p = " << *p << endl;
        cout << endl;
    }
}

// =====================================================================
// 3. TERS SIRA: ONCE RETARGET -> LEAK
// =====================================================================
//   int* p = new int(5);
//   int w = 20;
//   p = &w;        // 5'in kutusunun TEK anahtari ezildi
//   // delete p;   // artik ise yaramaz: p stack'i gosteriyor (bkz. 4)
// 5'in kutusu heap'te "dolu" kaldi, adresini bilen kimse yok: LEAK.
// Kural: bir heap kutusunun SON anahtarinin uzerine yazmadan once o
// kutuyu iade et (ya da adresi baska bir pointer'a sakla).

namespace terssira {
    void demo()
    {
        cout << "--- 3. Ters sira (duzeltilmis) ---" << endl;
        int* p = new int(5);
        int* yedek = p;          // adresi once guvene al
        int w = 20;
        p = &w;                  // artik p'yi cevirmek guvenli
        cout << "  *p = " << *p << ", *yedek = " << *yedek << endl;
        delete yedek;            // heap kutusu yedek uzerinden iade
        yedek = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 4. STACK KUTUSUNU DELETE ETMEK -> YASAK
// =====================================================================
//   int w = 20;
//   int* p = &w;
//   // delete p;   UNDEFINED BEHAVIOR
// delete sadece new'den gelen adreslere uygulanir. w'nun kutusunu
// heap manager hic vermedi; kaydinda yok. VS Debug'da debug heap bunu
// yakalar ve assertion penceresi acar (beklenen: _CrtIsValidHeapPointer).
// DOGRULANACAK: delete &w; satirini VS'de bir kez calistir, gercek mesaji
// buraya yapistir.
// w'yu temizleyen } . Senin bir sey yapmana gerek yok.
// Derleyici bunu genelde yakalamaz: p'nin nereyi gosterdigini
// compile time'da her zaman bilemez. Bu yuzden kural sende.

// =====================================================================
// 5. AYNI POINTER'I BOLGELER ARASINDA GEZDIRMEK
// =====================================================================
// Pointer'in TURU (int*) bolge bilgisi tasimaz. Ayni p bir an heap'i,
// bir an stack'i gosterebilir. Hangisini gosterdigini SEN takip edersin.

namespace gezinti {
    void demo()
    {
        cout << "--- 5. Bolgeler arasi gezinti ---" << endl;
        int w = 20;
        int* p = new int(5);                 // HEAP
        cout << "  heap  : *p = " << *p << endl;
        delete p;                            // once iade

        p = &w;                              // STACK
        cout << "  stack : *p = " << *p << endl;
        // burada delete YOK: p stack'i gosteriyor

        p = new int(7);                      // tekrar HEAP (yeni kutu)
        cout << "  heap  : *p = " << *p << endl;
        delete p;                            // bu kutuyu da iade
        p = nullptr;
        cout << endl;
    }
}

// =====================================================================
// 6. IKI POINTER, TEK KUTU
// =====================================================================
// Adres kopyalanabilir: iki pointer ayni heap kutusunu gosterebilir.
//   int* a = new int(9);
//   int* b = a;          // b, a'nin KOPYASI: ayni adres
//   delete a;            // kutu iade edildi
//   a = nullptr;         // a temizlendi...
//   // cout << *b;       // ...ama b hala eski adresi tutuyor: DANGLING
//   // delete b;         // DOUBLE DELETE: ayni kutuyu ikinci kez iade, UB
// a = nullptr yazmak sadece a'yi korur; kopyalari haberdar etmez.
// Kural: bir heap kutusunun SAHIBI (ownership) tek olmali. Digerleri
// sadece bakar, asla delete etmez. (Bu sorunu kokten cozen araclar:
// unique_ptr ve shared_ptr, Checkpoint 5.)

namespace ikipointer {
    void demo()
    {
        cout << "--- 6. Iki pointer, tek kutu ---" << endl;
        int* sahip = new int(9);
        int* bakan = sahip;
        cout << "  sahip = " << sahip << ", bakan = " << bakan << " (ayni adres)" << endl;
        cout << "  *bakan = " << *bakan << endl;
        delete sahip;          // sadece sahip iade eder
        sahip = nullptr;
        bakan = nullptr;       // kopyayi da elle temizlemek gerekir
        cout << endl;
    }
}

// =====================================================================
// 7. GUVENLI KALIP: DELETE + NULLPTR + KONTROL
// =====================================================================
//   delete p;
//   p = nullptr;
//   if (p != nullptr) { ... *p ... }
// - nullptr sayesinde "bu anahtar gecerli mi?" sorusu cevaplanabilir.
// - delete nullptr guvenlidir: hicbir sey yapmaz. Bu yuzden nullptr'a
//   cekilmis bir pointer'i yanlislikla tekrar delete etmek zarar vermez
//   (eski adresle ikinci delete ise double delete olurdu).

namespace guvenli {
    void demo()
    {
        cout << "--- 7. Guvenli kalip ---" << endl;
        int* p = new int(3);
        delete p;
        p = nullptr;
        delete p;              // nullptr'i delete etmek: zararsiz
        if (p != nullptr)
        {
            cout << "  *p = " << *p << endl;
        }
        else
        {
            cout << "  p bos, dereference edilmedi" << endl;
        }
        cout << endl;
    }
}

// =====================================================================
// 8. IZ SURME ALISTIRMASI
// =====================================================================
// Cevaplari asagida. Once kendin doldur: her satirdan sonra p nereyi
// gosteriyor, heap'te yasayan kutu var mi?
//
//   int a = 1;
//   int* p = new int(2);   // (1)
//   int* q = p;            // (2)
//   p = &a;                // (3)
//   *p = 10;               // (4)
//   delete q;              // (5)
//   q = nullptr;           // (6)
//
// Cevaplar:
//   (1) p -> HEAP(2).                        heap'te 1 canli kutu
//   (2) q -> ayni HEAP(2).                   anahtar iki kopyada
//   (3) p -> STACK(a). HEAP(2)'nin anahtari sadece q'da. Leak YOK,
//       cunku q hala tutuyor.
//   (4) a = 10 (p a'yi gosteriyor).          heap'e dokunulmadi
//   (5) HEAP(2) iade edildi. q dangling.     heap'te canli kutu yok
//   (6) q temizlendi. Sonuc: a = 10, p -> a, leak yok.

namespace iz {
    void demo()
    {
        cout << "--- 8. Iz surme ---" << endl;
        int a = 1;
        int* p = new int(2);
        int* q = p;
        p = &a;
        *p = 10;
        delete q;
        q = nullptr;
        cout << "  a = " << a << ", *p = " << *p << endl;
        cout << endl;
    }
}

int main()
{
    dogrusira::demo();
    terssira::demo();
    gezinti::demo();
    ikipointer::demo();
    guvenli::demo();
    iz::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra lifecycle.cpp -o program
