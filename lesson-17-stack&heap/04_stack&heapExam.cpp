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

// HARITA
// Soru: hangi degiskenler stack'te, hangileri heap'te?
// Cevap: ismi olan her yerel degisken STACK'te: a, b, c, ptr1, ptr2.
// HEAP'te sadece new'in actigi isimsiz kutular var: *ptr1 ve *ptr2.
// Puf noktasi: "pointer heap'te" degil, pointer'in GOSTERDIGI kutu heap'te.
//
// ------------------------------------------------------------
// 1. KURAL: ISIM STACK'TE, new'IN KUTUSU HEAP'TE
// ------------------------------------------------------------
// exampleFunction cagrildiginda onun icin bir stack frame acilir. Fonksiyon
// icinde tanimlanan her degisken (automatic storage) bu frame'e girer;
// tipi ne olursa olsun, pointer da dahil.
// new ise heap manager'dan isimsiz bir kutu ister. O kutuya ancak adresiyle,
// yani bir pointer uzerinden ulasilir.
//
//   STACK (exampleFunction frame)          HEAP
//   a    [ 10 ]
//   b    [ 5.5f ]
//   ptr1 [ 0x2010 ] ------------------->   [ 20 ]   @0x2010  (4 bayt)
//   c    [ 'X' ]
//   ptr2 [ 0x2030 ] ------------------->   [ 7.8 ]  @0x2030  (8 bayt)
//
// ------------------------------------------------------------
// 2. POINTER'IN BOYUTU GOSTERDIGI TIPTEN BAGIMSIZ
// ------------------------------------------------------------
// ptr1 (int*) ve ptr2 (double*) ikisi de 8 bayt (x64): ikisi de sadece bir
// adres tutar. Tip, adresin KENDISINI degil, o adreste kac bayt okunacagini
// ve pointer arithmetic'te adimin buyuklugunu belirler.
//   *ptr1 -> 4 bayt okunur (int)
//   *ptr2 -> 8 bayt okunur (double)
//
// float b = 5.5; -> 5.5 bir double literal; float'a donusturulerek yazilir.
// 5.5 = 101.1 (binary) float'ta tam temsil edilir, kayip yok. 5.5f yazmak
// donusumu ortadan kaldirir.
//
// ------------------------------------------------------------
// 3. KIM NEYI TEMIZLER
// ------------------------------------------------------------
//     ad      bolge   boyut   kim temizler
//     a       STACK   4       }
//     b       STACK   4       }
//     c       STACK   1       }
//     ptr1    STACK   8       }
//     ptr2    STACK   8       }
//     *ptr1   HEAP    4       delete ptr1   (6)
//     *ptr2   HEAP    8       delete ptr2   (7)
//
// delete ptr1 heap kutusunu iade eder; ptr1 stack'te eski adresle durur
// (dangling). Fonksiyon hemen bittigi icin kullanilmiyor, sorun yok.
// } gelince frame kalkar: bes isim ayni anda yok olur. Iki new, iki delete:
// leak yok.
//
// main exampleFunction'i cagirdiginda yeni frame main'in frame'inin
// ustune eklenir, fonksiyon bitince kalkar (LIFO).
//
// Not: a, b, c kullanilmadigi icin g++ uc uyari verir:
//   warning: unused variable 'a' [-Wunused-variable]
//   warning: unused variable 'b' [-Wunused-variable]
//   warning: unused variable 'c' [-Wunused-variable]
// Sorunun kendisi bunlarin varligina dayandigi icin birakildi.
// #include <iostream> da kullanilmiyor (cout yok); program onsuz derlenir.
//
// CIKTI: yok (program hicbir sey basmaz)
// COMPILE: g++ -std=c++17 -Wall -Wextra stackquiz.cpp -o program
