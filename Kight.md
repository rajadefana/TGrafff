# The Knight's Tour Solver (C++)

Program konsol berbasis **C++** untuk menyelesaikan masalah klasik **Knight's Tour** pada papan catur berukuran $8 \times 8$ menggunakan kombinasi **Backtracking**, **Warnsdorff's Rule** (heuristik derajat minimum), dan pengacakan tie-breaker (`std::mt19937`).

---

## Mode Perjalanan (Open Tour vs. Closed Tour)

Program mendukung dua jenis perjalanan berdasarkan input pilihan pengguna: **Open Tour** (mengunjungi 64 kotak tanpa harus kembali menyerang titik awal) dan **Closed Tour** (kotak ke-64 harus dapat menyerang kembali posisi awal dalam satu langkah kuda).

```cpp
closedTour = (pilihan == 2);

if (langkah == N * N) {
    if (!closedTour) {
        return true;
    }

    // Closed Tour harus kembali menyerang posisi awal
    return bisaMenyerang(x, y, startX, startY);
}
```

---

## Representasi Papan & Pemetaan Koordinat

Papan direpresentasikan sebagai matriks `int papan[8][8]` di mana nilai `0` menandakan kotak belum dikunjungi, sedangkan angka `1`–`64` mencatat urutan langkah. Koordinat catur `A-H` dan `1-8` dipetakan ke indeks array `0..7` agar sesuai dengan orientasi tampilan papan dari baris `8` ke `1`.

```cpp
const int N = 8;
int papan[N][N];

// Mengubah koordinat menjadi indeks array
startX = 8 - baris;
startY = kolom - 'A';
```

---

## Validasi Gerakan & Pengecekan Serangan Kuda

Kuda bergerak dalam pola huruf "L" menggunakan array offset `dx` dan `dy`. Fungsi `valid()` membatasi pergerakan agar tetap berada di dalam papan dan belum pernah dikunjungi, sedangkan `bisaMenyerang()` memeriksa apakah dua koordinat terpisah sejauh `(2, 1)` atau `(1, 2)`.

```cpp
int dx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int dy[8] = {1, 2, 2, 1, -1, -2, -2, -1};

bool valid(int x, int y) {
    return (x >= 0 && x < N &&
            y >= 0 && y < N &&
            papan[x][y] == 0);
}

bool bisaMenyerang(int x1, int y1, int x2, int y2) {
    int a = abs(x1 - x2);
    int b = abs(y1 - y2);

    return (a == 2 && b == 1) ||
           (a == 1 && b == 2);
}
```

---

## Heuristik Warnsdorff & Tie-Breaker Acak

`hitungDerajat()` menghitung jumlah langkah valid lanjutan dari sebuah kotak kandidat. Kandidat diurutkan berdasarkan `derajat` terkecil agar jalur tidak cepat buntu, dan bila ada derajat yang sama, nilai `acak` dari `std::mt19937` memecah seri secara acak.

```cpp
struct Kandidat {
    int x, y;
    int derajat;
    int acak;
};

sort(kandidat.begin(), kandidat.end(),
    [](const Kandidat& a, const Kandidat& b) {
        if (a.derajat != b.derajat) {
            return a.derajat < b.derajat;
        }

        return a.acak < b.acak;
    }
);
```

---

## Rekursi & Backtracking

Fungsi `knightTour()` menandai langkah berikutnya pada `papan`, lalu memanggil dirinya secara rekursif. Jika cabang tersebut gagal menemukan solusi penuh, nilai pada `papan` dikembalikan ke `0` (*backtrack*) sebelum mencoba kandidat lain.

```cpp
for (const Kandidat& k : kandidat) {
    papan[k.x][k.y] = langkah + 1;

    if (knightTour(k.x, k.y, langkah + 1)) {
        return true;
    }

    // Backtracking
    papan[k.x][k.y] = 0;
}
```

---

## Visualisasi Papan & Daftar Rute

Setelah rute ditemukan, `tampilPapan()` mencetak grid $8 \times 8$ berlabel kolom `A`–`H` dan baris `8`–`1`, sementara `tampilRute()` menampilkan urutan langkah `1`–`64` (serta langkah ke-`65` untuk *Closed Tour*) dalam notasi catur.

```cpp
cout << langkah << ". "
     << char('A' + j)
     << 8 - i << endl;

if (closedTour) {
    cout << "65. Kembali ke "
         << char('A' + startY)
         << 8 - startX << endl;
}
```

---

## Kompilasi & Menjalankan

Program menggunakan fitur standar C++ modern seperti `<random>` dan ekspresi lambda, sehingga disarankan dikompilasi menggunakan standar minimal **C++11** (contoh di bawah memakai **C++17**).

```bash
g++ -std=c++17 -O2 -Wall -Wextra knights_tour.cpp -o knights_tour
./knights_tour
```
