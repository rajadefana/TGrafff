
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;

    cout << "========================================\n";
    cout << "  LONGEST INCREASING SUBSEQUENCE (LIS)\n";
    cout << "========================================\n";

    cout << "Masukkan jumlah elemen: ";
    cin >> n;

    if (cin.fail() || n <= 0) {
        cout << "Input tidak valid!\n";
        return 0;
    }

    vector<int> arr(n);

    cout << "\nMasukkan " << n << " elemen:\n";
    for (int i = 0; i < n; i++) {
        cout << "Elemen ke-" << i + 1 << ": ";
        cin >> arr[i];

        if (cin.fail()) {
            cout << "Input tidak valid!\n";
            return 0;
        }
    }

    // Menyimpan nilai akhir setiap panjang subsequence
    vector<int> tails;

    // Menyimpan indeks elemen pada tails
    vector<int> tailsIndex;

    // Menyimpan indeks elemen sebelumnya
    vector<int> prev(n, -1);

    // Mencari Longest Increasing Subsequence
    for (int i = 0; i < n; i++) {

        int pos = lower_bound(
            tails.begin(),
            tails.end(),
            arr[i]
        ) - tails.begin();

        if (pos > 0) {
            prev[i] = tailsIndex[pos - 1];
        }

        if (pos == tails.size()) {
            tails.push_back(arr[i]);
            tailsIndex.push_back(i);
        } else {
            tails[pos] = arr[i];
            tailsIndex[pos] = i;
        }
    }

    // Merekonstruksi subsequence
    vector<int> lis;

    int idx = tailsIndex.back();

    while (idx != -1) {
        lis.push_back(arr[idx]);
        idx = prev[idx];
    }

    reverse(lis.begin(), lis.end());

    // Menampilkan hasil
    cout << "\n========================================\n";
    cout << "              HASIL LIS\n";
    cout << "========================================\n";

    cout << "Jumlah elemen awal : " << n << endl;
    cout << "Panjang LIS        : " << lis.size() << endl;

    cout << "Subsequence        : ";
    for (int i = 0; i < lis.size(); i++) {
        cout << lis[i] << " ";
    }

    cout << "\n========================================\n";

    return 0;
}
