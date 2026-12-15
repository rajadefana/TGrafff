# Largest Monotonically Increasing Subsequence Menggunakan Tree (C++)

Program konsol berbasis **C++** untuk mencari **Largest Monotonically Increasing Subsequence (LIS)** (subsequence menaik ketat) dari deretan bilangan dengan memodelkan seluruh kemungkinan urutan naik sebagai **n-ary Tree** dan menelusurinya menggunakan **DFS + Backtracking**.

---

## Struktur Node Tree & Penyimpanan Hasil Terbaik

Setiap node pada pohon menyimpan satu nilai bilangan (`nilai`) serta daftar pointer ke node anak (`vector<Node*> anak`). Variabel global `terbaik` menyimpan subsequence menaik terpanjang yang ditemukan selama penelusuran.

```cpp
struct Node {
    int nilai;
    vector<Node*> anak;
    
    Node(int x) {
        nilai = x;
    }
};

// Variabel untuk menyimpan LIS terpanjang
vector<int> terbaik;
```

---

## Pembentukan Tree Secara Rekursif

Fungsi `buatTree()` membentuk cabang untuk setiap elemen setelah indeks `posisi` yang nilainya lebih besar secara ketat (`data[i] > data[posisi]`). Selanjutnya `bangunTree()` membuat node `Root` bernilai sentinel `-1` dan menghubungkannya ke seluruh elemen array sebagai titik awal yang mungkin.

```cpp
Node* buatTree(vector<int>& data, int posisi) {

    Node* node = new Node(data[posisi]);

    // Mencari elemen berikutnya yang lebih besar
    for (int i = posisi + 1; i < data.size(); i++) {

        if (data[i] > data[posisi]) {
            node->anak.push_back(buatTree(data, i));
        }
    }

    return node;
}

Node* bangunTree(vector<int>& data) {

    Node* root = new Node(-1);

    for (int i = 0; i < data.size(); i++) {
        root->anak.push_back(buatTree(data, i));
    }

    return root;
}
```

---

## Visualisasi Struktur Tree

Fungsi `tampilTree()` mencetak struktur pohon secara hierarkis berdasarkan kedalaman (`level`) menggunakan indentasi dan karakter `|-- ` agar hubungan induk-anak tiap elemen mudah dibaca.

```cpp
void tampilTree(Node* root, int level = 0) {

    if (level == 0) {
        cout << "Root" << endl;
    } else {
        for (int i = 1; i < level; i++) {
            cout << "    ";
        }

        cout << "|-- " << root->nilai << endl;
    }

    for (Node* child : root->anak) {
        tampilTree(child, level + 1);
    }
}
```

---

## Pencarian LIS dengan DFS & Backtracking

Fungsi `cariLIS()` menelusuri setiap jalur dari `Root` ke daun (`child`). Nilai node (selain `-1`) dimasukkan ke `jalur`, lalu panjang `jalur` dibandingkan dengan `terbaik`. Saat kembali dari rekursi, elemen terakhir dikeluarkan (`pop_back()`) untuk mencoba cabang lainnya.

```cpp
void cariLIS(Node* node, vector<int>& jalur) {

    if (node->nilai != -1) {
        jalur.push_back(node->nilai);
    }

    // Memperbarui subsequence terpanjang
    if (jalur.size() > terbaik.size()) {
        terbaik = jalur;
    }

    // Menelusuri seluruh anak
    for (Node* child : node->anak) {
        cariLIS(child, jalur);
    }

    // Backtracking
    if (node->nilai != -1) {
        jalur.pop_back();
    }
}
```

---

## Pembersihan Memori Dinamis

Karena node dialokasikan menggunakan `new`, fungsi `hapusTree()` melakukan traversi *post-order* untuk menghapus seluruh anak terlebih dahulu sebelum `delete root` agar tidak terjadi *memory leak*.

```cpp
void hapusTree(Node* root) {

    for (Node* child : root->anak) {
        hapusTree(child);
    }

    delete root;
}
```

---

## Alur Utama & Kompilasi

Pada `main()`, program memvalidasi jumlah elemen (`n > 0`) dan setiap nilai input, membangun serta menampilkan tree, menjalankan `cariLIS()`, mencetak urutan awal beserta LIS terpanjang dan panjangnya, lalu membersihkan memori.

```cpp
    // Membangun Tree
    Node* root = bangunTree(data);

    // Menampilkan Tree
    cout << "\n========== STRUKTUR TREE ==========" << endl;
    tampilTree(root);

    // Mencari LIS
    vector<int> jalur;
    cariLIS(root, jalur);
```

Kompilasi dan jalankan menggunakan `g++`:

```bash
g++ -std=c++17 -O2 -Wall -Wextra lis_tree.cpp -o lis_tree
./lis_tree
```

---

## Catatan Teknis

* **Nilai Sentinel `-1`**: Saat ini `-1` dipakai sebagai penanda `Root`; jika input berpotensi mengandung bilangan negatif (termasuk `-1`), penggunaan pointer/flag terpisah atau `optional` akan lebih aman.
* **Kompleksitas**: Pendekatan pohon semua subsequence menaik ini sangat jelas untuk visualisasi dan pembelajaran struktur data tree, namun jumlah node dapat tumbuh eksponensial pada input besar sehingga pada kasus skala besar umumnya dipadukan dengan *Dynamic Programming* atau *binary search*.
