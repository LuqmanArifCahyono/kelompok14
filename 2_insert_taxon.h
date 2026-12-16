#ifndef INSERT_TAXON_H
#define INSERT_TAXON_H

#include <iostream>
#include <string>
#include "tree_adt.h"
#include "traversal_helper.h"

// Menyisipkan 1 jalur taksonomi lengkap (7 tingkat) menggunakan createNode & insertChild
// [Mekanisme: Top-Down Pointer Traversal / Loop Linear (Non-LIFO/FIFO)]
// Menelusuri dari Kingdom (level 0) ke Spesies (level 6); node yang sudah ada dipakai ulang (merge),
// sedangkan node baru hanya dibuat pada tingkat yang belum ada di pohon.
inline void insertTaxonPath(TaxonNode*& root, const string data[7], int& totalNode) {
    TaxonNode* current = nullptr;

    // Level 0: Kingdom (Root atau sibling dari Root)
    if (root == nullptr) {
        root = createNode(TINGKAT_TAKSON[0], data[0]);
        totalNode++;
        current = root;
    } else {
        TaxonNode* temp = root;
        TaxonNode* prev = nullptr;
        while (temp != nullptr) {
            if (toLowerStr(temp->nama) == toLowerStr(data[0])) {
                current = temp;
                break;
            }
            prev = temp;
            temp = temp->nextSibling;
        }
        if (current == nullptr) {
            current = createNode(TINGKAT_TAKSON[0], data[0]);
            totalNode++;
            prev->nextSibling = current;
        }
    }

    // Level 1 s.d. 6: Filum hingga Spesies
    for (int i = 1; i < 7; i++) {
        TaxonNode* existing = findDirectChild(current, data[i]);
        if (existing == nullptr) {
            TaxonNode* newChild = createNode(TINGKAT_TAKSON[i], data[i]);
            insertChild(current, newChild);
            totalNode++;
            current = newChild;
        } else {
            current = existing;
        }
    }
}

// Fitur 2A: Menambah 1 node klasifikasi di bawah induk tertentu (Insert Child)
// [Mekanisme: Cari induk pakai LIFO (DFS) / FIFO (BFS), lalu tempel anak via Pointer Linear]
// Untuk 'ROOT' menelusuri nextSibling teratas hingga ujung; untuk induk lain mencari node lewat
// searchNodeByChoice, memvalidasi tingkat anak & anti-duplikat, lalu menyambung via insertChild.
inline void inputChildNode(TaxonNode*& root, int& totalNode) {
    cout << "\n--- Tambah 1 Node Klasifikasi (Insert Child) ---\n";
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    cin.ignore(10000, '\n');
    string namaInduk, tingkatInduk, namaBaru, tingkatBaru;
    cout << "Masukkan nama simpul induk (atau 'ROOT' untuk tambah Kingdom baru): ";
    getline(cin, namaInduk);
    namaInduk = trimStr(namaInduk);

    if (namaInduk.empty()) {
        cout << "[!] Nama simpul induk tidak boleh kosong.\n";
        return;
    }

    // Kasus khusus: menambah Kingdom baru di tingkat teratas
    if (toLowerStr(namaInduk) == "root") {
        cout << "Masukkan nama Kingdom baru: ";
        getline(cin, namaBaru);
        namaBaru = trimStr(namaBaru);
        if (namaBaru.empty()) {
            cout << "[!] Nama Kingdom tidak boleh kosong.\n";
            return;
        }
        if (findRootSibling(root, namaBaru) != nullptr) {
            cout << "[!] Kingdom \"" << namaBaru << "\" sudah ada.\n";
            return;
        }
        TaxonNode* newKingdom = createNode(TINGKAT_TAKSON[0], namaBaru);
        if (root == nullptr) {
            root = newKingdom;
        } else {
            TaxonNode* tail = root;
            while (tail->nextSibling != nullptr) tail = tail->nextSibling;
            tail->nextSibling = newKingdom;
        }
        totalNode++;
        cout << "[OK] Kingdom \"" << namaBaru << "\" berhasil ditambahkan. Total simpul: " << totalNode << "\n";
        return;
    }

    if (root == nullptr) {
        cout << "[!] Pohon masih kosong. Gunakan 'ROOT' atau tambah jalur lengkap terlebih dahulu.\n";
        return;
    }

    cout << "Filter tingkat simpul induk (opsional, Enter jika bebas): ";
    getline(cin, tingkatInduk);
    tingkatInduk = trimStr(tingkatInduk);

    TaxonNode* parentNode = searchNodeByChoice(root, namaInduk, tingkatInduk, metode);
    if (parentNode == nullptr) {
        cout << "[!] Simpul induk \"" << namaInduk << "\" tidak ditemukan.\n";
        return;
    }

    int parentLevel = getTingkatIndex(parentNode->tingkat);
    if (parentLevel == -1 || parentLevel >= 6) {
        cout << "[!] Tidak dapat menambah anak di bawah tingkat [" << parentNode->tingkat << "].\n";
        return;
    }

    string expectedChildLevel = TINGKAT_TAKSON[parentLevel + 1];
    cout << "Simpul induk ditemukan: [" << parentNode->tingkat << "] " << parentNode->nama << "\n";
    cout << "Tingkat takson anak yang diharapkan: " << expectedChildLevel << "\n";
    cout << "Masukkan tingkat takson simpul baru (Enter untuk '" << expectedChildLevel << "'): ";
    getline(cin, tingkatBaru);
    tingkatBaru = trimStr(tingkatBaru);
    if (tingkatBaru.empty()) {
        tingkatBaru = expectedChildLevel;
    } else if (toLowerStr(tingkatBaru) != toLowerStr(expectedChildLevel)) {
        cout << "[!] Tingkatan tidak valid! Di bawah [" << parentNode->tingkat
             << "] harus berupa [" << expectedChildLevel << "].\n";
        return;
    }

    cout << "Masukkan nama " << expectedChildLevel << " baru: ";
    getline(cin, namaBaru);
    namaBaru = trimStr(namaBaru);
    if (namaBaru.empty()) {
        cout << "[!] Nama simpul baru tidak boleh kosong.\n";
        return;
    }

    if (findDirectChild(parentNode, namaBaru) != nullptr) {
        cout << "[!] Data duplikat: \"" << namaBaru << "\" sudah ada di bawah " << parentNode->nama << ".\n";
        return;
    }

    TaxonNode* newNode = createNode(expectedChildLevel, namaBaru);
    insertChild(parentNode, newNode);
    totalNode++;

    cout << "[OK] Simpul [" << newNode->tingkat << "] " << newNode->nama
         << " berhasil ditambahkan di bawah [" << parentNode->tingkat << "] " << parentNode->nama
         << ". Total simpul: " << totalNode << "\n";
}

// Fitur 2B: Input jalur taksonomi lengkap (7 tingkat) dari pengguna via CLI
// [Mekanisme: Loop Input Sekuensial 7 Tingkat -> insertTaxonPath (Non-LIFO/FIFO)]
// Membaca 7 tingkatan dari Kingdom s.d. Spesies secara berurutan (wajib terisi), memproses
// penambahan jalur lewat insertTaxonPath, lalu memverifikasi dan mencetak parent simpul akhir.
inline void inputTaksonBaru(TaxonNode*& root, int& totalNode) {
    string data[7];
    cout << "\n--- Tambah Jalur Taksonomi Lengkap (7 Tingkat) ---\n";
    cin.ignore(10000, '\n');
    for (int i = 0; i < 7; i++) {
        cout << "Masukkan " << TINGKAT_TAKSON[i] << " : ";
        getline(cin, data[i]);
        data[i] = trimStr(data[i]);
        if (data[i].empty()) {
            cout << "[!] Input " << TINGKAT_TAKSON[i] << " tidak boleh kosong. Penambahan dibatalkan.\n";
            return;
        }
    }
    insertTaxonPath(root, data, totalNode);

    TaxonNode* curr = findRootSibling(root, data[0]);
    for (int i = 1; i < 7 && curr != nullptr; i++) {
        curr = findDirectChild(curr, data[i]);
    }
    if (curr != nullptr) {
        cout << "[OK] Simpul akhir tersimpan: [" << curr->tingkat << "] " << curr->nama
             << " (Parent: " << (curr->parent ? curr->parent->nama : "-") << ")\n";
    }
    cout << "[OK] Klasifikasi berhasil diproses! Total simpul saat ini: "
         << totalNode << " node.\n";
}

// Menu sub-pilihan Tambah Data Klasifikasi (Fitur 2)
// [Mekanisme: Sub-menu if/else (Non-LIFO/FIFO)]
// Mengarahkan ke Mode 1 (inputChildNode / Insert Child) atau Mode 2 (inputTaksonBaru / 7 tingkat).
inline void menuTambahData(TaxonNode*& root, int& totalNode) {
    int sub = 0;
    cout << "\n=== MENU TAMBAH DATA KLASIFIKASI ===\n";
    cout << "1. Tambah 1 Node di Bawah Simpul Induk (Insert Child)\n";
    cout << "2. Tambah Jalur Taksonomi Lengkap (Kingdom s.d. Spesies)\n";
    cout << "Pilih mode [1-2]: ";
    if (!(cin >> sub)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input tidak valid.\n";
        return;
    }
    if (sub == 1) {
        inputChildNode(root, totalNode);
    } else if (sub == 2) {
        inputTaksonBaru(root, totalNode);
    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
}

#endif
