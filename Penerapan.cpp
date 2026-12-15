
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Struktur Node Tree
struct Node {
    int nilai;
    vector<Node*> anak;
    
    Node(int x) {
        nilai = x;
    }
};

// Variabel untuk menyimpan LIS terpanjang
vector<int> terbaik;

// Membentuk Tree secara rekursif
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

// Membentuk Root
Node* bangunTree(vector<int>& data) {

    Node* root = new Node(-1);

    for (int i = 0; i < data.size(); i++) {
        root->anak.push_back(buatTree(data, i));
    }

    return root;
}

// Menampilkan struktur Tree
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

// Mencari subsequence terpanjang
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

// Menghapus seluruh node Tree
void hapusTree(Node* root) {

    for (Node* child : root->anak) {
        hapusTree(child);
    }

    delete root;
}

int main() {

    int n;

    cout << "======================================" << endl;
    cout << " LARGEST MONOTONICALLY INCREASING SUBSEQUENCE" << endl;
    cout << "          MENGGUNAKAN TREE" << endl;
    cout << "======================================" << endl;

    cout << "Masukkan jumlah elemen: ";
    cin >> n;

    if (cin.fail() || n <= 0) {
        cout << "Input tidak valid!" << endl;
        return 0;
    }

    vector<int> data(n);

    cout << "\nMasukkan elemen bilangan:" << endl;

    for (int i = 0; i < n; i++) {
        cout << "Elemen ke-" << i + 1 << ": ";
        cin >> data[i];

        if (cin.fail()) {
            cout << "Input tidak valid!" << endl;
            return 0;
        }
    }

    // Membangun Tree
    Node* root = bangunTree(data);

    // Menampilkan Tree
    cout << "\n========== STRUKTUR TREE ==========" << endl;
    tampilTree(root);

    // Mencari LIS
    vector<int> jalur;
    cariLIS(root, jalur);

    // Menampilkan hasil
    cout << "\n========== HASIL PENCARIAN ==========" << endl;

    cout << "Urutan awal: ";
    for (int x : data) {
        cout << x << " ";
    }

    cout << "\n\nLargest Monotonically Increasing Subsequence: ";

    for (int x : terbaik) {
        cout << x << " ";
    }

    cout << "\nPanjang subsequence: " << terbaik.size() << endl;

    cout << "======================================" << endl;

    // Membersihkan memori
    hapusTree(root);

    return 0;
}
