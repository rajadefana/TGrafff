
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

const int N = 8;

// Kemungkinan gerakan kuda
int dx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int dy[8] = {1, 2, 2, 1, -1, -2, -2, -1};

int papan[N][N];

// Posisi awal kuda
int startX, startY;

// Mode perjalanan
bool closedTour;

// Generator angka acak untuk variasi urutan pencarian
mt19937 rng(random_device{}());

// Memeriksa apakah posisi berada di dalam papan
bool valid(int x, int y) {
    return (x >= 0 && x < N &&
            y >= 0 && y < N &&
            papan[x][y] == 0);
}

// Menghitung jumlah gerakan lanjutan
int hitungDerajat(int x, int y) {
    int jumlah = 0;

    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (valid(nx, ny)) {
            jumlah++;
        }
    }

    return jumlah;
}

// Memeriksa apakah dua posisi dapat dijangkau kuda
bool bisaMenyerang(int x1, int y1, int x2, int y2) {
    int a = abs(x1 - x2);
    int b = abs(y1 - y2);

    return (a == 2 && b == 1) ||
           (a == 1 && b == 2);
}

// Struktur kandidat gerakan
struct Kandidat {
    int x, y;
    int derajat;
    int acak;
};

// Fungsi Backtracking
bool knightTour(int x, int y, int langkah) {

    // Semua kotak sudah dikunjungi
    if (langkah == N * N) {

        if (!closedTour) {
            return true;
        }

        // Closed Tour harus kembali menyerang posisi awal
        return bisaMenyerang(x, y, startX, startY);
    }

    vector<Kandidat> kandidat;

    // Mencari semua gerakan yang memungkinkan
    for (int i = 0; i < 8; i++) {

        int nx = x + dx[i];
        int ny = y + dy[i];

        if (valid(nx, ny)) {

            Kandidat k;

            k.x = nx;
            k.y = ny;
            k.derajat = hitungDerajat(nx, ny);
            k.acak = rng();

            kandidat.push_back(k);
        }
    }

    // Warnsdorff's Rule:
    // Memprioritaskan kotak dengan derajat terkecil
    sort(kandidat.begin(), kandidat.end(),
        [](const Kandidat& a, const Kandidat& b) {
            if (a.derajat != b.derajat) {
                return a.derajat < b.derajat;
            }

            return a.acak < b.acak;
        }
    );

    // Mencoba setiap kemungkinan gerakan
    for (const Kandidat& k : kandidat) {

        papan[k.x][k.y] = langkah + 1;

        if (knightTour(k.x, k.y, langkah + 1)) {
            return true;
        }

        // Backtracking
        papan[k.x][k.y] = 0;
    }

    return false;
}

// Menampilkan papan catur
void tampilPapan() {

    cout << "\n========== PAPAN PERJALANAN ==========\n\n";

    cout << "    A   B   C   D   E   F   G   H\n";
    cout << "  +---+---+---+---+---+---+---+---+\n";

    for (int i = 0; i < N; i++) {

        cout << 8 - i << " |";

        for (int j = 0; j < N; j++) {

            if (papan[i][j] < 10) {
                cout << " " << papan[i][j] << " |";
            } else {
                cout << papan[i][j] << " |";
            }
        }

        cout << "\n  +---+---+---+---+---+---+---+---+\n";
    }
}

// Menampilkan urutan rute perjalanan
void tampilRute() {

    cout << "\n========== RUTE PERJALANAN ==========\n";

    for (int langkah = 1; langkah <= N * N; langkah++) {

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {

                if (papan[i][j] == langkah) {
                    cout << langkah << ". "
                         << char('A' + j)
                         << 8 - i << endl;
                }
            }
        }
    }

    if (closedTour) {
        cout << "65. Kembali ke "
             << char('A' + startY)
             << 8 - startX << endl;
    }
}

int main() {

    int pilihan;
    char kolom;
    int baris;

    cout << "========================================\n";
    cout << "          THE KNIGHT'S TOUR\n";
    cout << "========================================\n";

    cout << "Pilih jenis perjalanan:\n";
    cout << "1. Open Tour\n";
    cout << "2. Closed Tour\n";

    cout << "Pilihan: ";
    cin >> pilihan;

    if (cin.fail() || (pilihan != 1 && pilihan != 2)) {
        cout << "Pilihan tidak valid!\n";
        return 0;
    }

    closedTour = (pilihan == 2);

    cout << "\nMasukkan posisi awal kuda.\n";
    cout << "Kolom (A-H): ";
    cin >> kolom;

    cout << "Baris (1-8): ";
    cin >> baris;

    kolom = toupper(kolom);

    if (kolom < 'A' || kolom > 'H' ||
        baris < 1 || baris > 8 ||
        cin.fail()) {

        cout << "\nPosisi awal tidak valid!\n";
        return 0;
    }

    // Mengubah koordinat menjadi indeks array
    startX = 8 - baris;
    startY = kolom - 'A';

    // Menginisialisasi papan
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            papan[i][j] = 0;
        }
    }

    // Menandai posisi awal
    papan[startX][startY] = 1;

    cout << "\n========================================\n";
    cout << "Sedang mencari rute perjalanan...\n";
    cout << "========================================\n";

    // Menjalankan algoritma Knight's Tour
    bool berhasil = knightTour(startX, startY, 1);

    if (berhasil) {

        cout << "\nRute berhasil ditemukan!\n";

        cout << "Jenis perjalanan: "
             << (closedTour ? "Closed Tour" : "Open Tour")
             << endl;

        cout << "Posisi awal: "
             << kolom << baris << endl;

        cout << "Jumlah kotak dikunjungi: 64\n";

        tampilPapan();
        tampilRute();

    } else {

        cout << "\nRute perjalanan tidak ditemukan.\n";
        cout << "Silakan coba posisi awal lainnya.\n";
    }

    return 0;
}
