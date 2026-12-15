#ifndef CLI_MENU_H
#define CLI_MENU_H

#include <iostream>

using namespace std;

// Menampilkan daftar menu utama CLI
inline void tampilkanMenuUtama(int totalNode) {
    cout << "\n======================================================\n";
    cout << "  SISTEM KLASIFIKASI TAKSONOMI BIOLOGI (LCRS TREE ADT)\n";
    cout << "  Total Simpul Aktif: " << totalNode << " node\n";
    cout << "======================================================\n";
    cout << "1. Visualisasi Tree (DFS / BFS)\n";
    cout << "2. Tambah Data Klasifikasi (Insert Node / Jalur)\n";
    cout << "3. DFS Search (Penelusuran Mendalam dengan Trace)\n";
    cout << "4. BFS Search (Penelusuran per Level dengan Trace)\n";
    cout << "5. Pencarian Spesies & Jalur Klasifikasi (DFS / BFS)\n";
    cout << "6. Filter Taksonomi (Daftar Spesies di Bawah Kategori)\n";
    cout << "7. Edit & Hapus Data Klasifikasi (Cascade Delete)\n";
    cout << "8. Benchmark Performa DFS vs BFS\n";
    cout << "9. Hapus / Reset Seluruh Pohon (deleteTree)\n";
    cout << "0. Keluar Program\n";
    cout << "Pilih menu [0-9]: ";
}

// Membaca pilihan angka menu dengan validasi input non-angka
inline int bacaPilihanMenu() {
    int pilihan = -1;
    if (!(cin >> pilihan)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input harus berupa angka.\n";
        return -1;
    }
    return pilihan;
}

#endif
