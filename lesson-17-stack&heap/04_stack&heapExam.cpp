#include <iostream>

void exampleFunction() {
    int a = 10;             // 1
    float b = 5.5;          // 2
    int* ptr1 = new int(20); // 3
    char c = 'X';           // 4
    double* ptr2 = new double(7.8); // 5

    delete ptr1; // 6
    delete ptr2; // 7
}

int main() {
    exampleFunction();
    return 0;
}

// ============================================================
// KODUN ACIKLAMASI
// ============================================================
// Soru: hangi degiskenler stack'te, hangileri heap'te?
// Cevap: a, b, c, ptr1, ptr2 STACK'te; *ptr1 ve *ptr2 HEAP'te.
//
// SATIR: #include <iostream>
//   Standart girdi/cikti kutuphanesi. Bu kodda aslinda kullanilmiyor
//   (cout yok); program onsuz da derlenir.
//
// SATIR: void exampleFunction() {
//   Fonksiyon cagrildiginda stack'te onun icin bir stack frame acilir.
//   Asagidaki butun yerel degiskenler bu frame'in icinde yer alir.
//
// SATIR: int a = 10;             // 1
//   Yerel int -> STACK, 4 bayt. Automatic storage: omru bu fonksiyonun
//   scope'u kadar.
//
// SATIR: float b = 5.5;          // 2
//   Yerel float -> STACK, 4 bayt. 5.5 aslinda double bir literal;
//   float'a donusturulerek yazilir (5.5 float'ta tam temsil edilir,
//   kayip yok).
//
// SATIR: int* ptr1 = new int(20); // 3
//   IKI yer acilir:
//   - ptr1: yerel pointer degiskeni -> STACK, 8 bayt (x64).
//   - *ptr1: new ile alinan isimsiz kutu -> HEAP, 4 bayt, icinde 20.
//   Sorunun puf noktasi: "pointer" heap'te DEGIL, gosterdigi kutu heap'te.
//
// SATIR: char c = 'X';           // 4
//   Yerel char -> STACK, 1 bayt.
//
// SATIR: double* ptr2 = new double(7.8); // 5
//   Ayni desen: ptr2 -> STACK (8 bayt, her pointer gibi),
//   *ptr2 -> HEAP (8 bayt double, icinde 7.8).
//   Pointer'in boyutu gosterdigi turden bagimsiz: int* de double* de 8 bayt.
//
// SATIR: delete ptr1; // 6
//   HEAP'teki 20'nin kutusunu iade eder. ptr1'in kendisi stack'te durur,
//   eski adresi tutmaya devam eder (dangling); fonksiyon hemen bittigi
//   icin burada sorun olmaz.
//
// SATIR: delete ptr2; // 7
//   HEAP'teki 7.8'in kutusunu iade eder. Iki new'in iki delete'i var:
//   leak yok.
//
// SATIR: }
//   Stack frame kalkar: a, b, c, ptr1, ptr2 ayni anda olur.
//   Heap'te bekleyen kutu kalmadi (6 ve 7 iade etti).
//   Ozet tablo:
//     ad      bolge   boyut   kim temizler
//     a       STACK   4       }
//     b       STACK   4       }
//     c       STACK   1       }
//     ptr1    STACK   8       }
//     ptr2    STACK   8       }
//     *ptr1   HEAP    4       delete ptr1
//     *ptr2   HEAP    8       delete ptr2
//
// SATIR: int main() {
//   Programin giris noktasi; main'in stack frame'i acilir.
//
// SATIR: exampleFunction();
//   Fonksiyon cagrilir: main'in frame'inin USTUNE exampleFunction'in
//   frame'i eklenir, is bitince kalkar (LIFO).
//
// SATIR: return 0;
//   Programin basariyla bittigini isletim sistemine bildirir.
//
// SATIR: }
//   main'in frame'i kalkar, program biter.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra stackquiz.cpp -o program
