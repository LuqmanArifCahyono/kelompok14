#ifndef EDIT_DELETE_H
#define EDIT_DELETE_H

#include <iostream>
#include <string>
#include "tree_adt.h"
#include "traversal_helper.h"

// Fitur 7A: Edit nama takson secara in-place
inline void editTaxonNode(TaxonNode* root) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    cout << "\n--- Edit Nama Takson ---\n";
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    cin.ignore(10000, '\n');
    string targetNama, tingkatFilter, namaBaru;
    cout << "Masukkan nama takson yang ingin diubah: ";
    getline(cin, targetNama);
    targetNama = trimStr(targetNama);
    if (targetNama.empty()) {
        cout << "[!] Nama takson tidak boleh kosong.\n";
        return;
    }

    cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
    getline(cin, tingkatFilter);
    tingkatFilter = trimStr(tingkatFilter);

    TaxonNode* target = searchNodeByChoice(root, targetNama, tingkatFilter, metode);
    if (target == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        return;
    }

    cout << "Takson ditemukan: [" << target->tingkat << "] " << target->nama << "\n";
    cout << "Masukkan nama baru: ";
    getline(cin, namaBaru);
    namaBaru = trimStr(namaBaru);
    if (namaBaru.empty()) {
        cout << "[!] Nama baru tidak boleh kosong.\n";
        return;
    }

    // Cegah duplikasi nama pada saudara sejajar
    TaxonNode* duplicateCheck = (target->parent == nullptr)
        ? findRootSibling(root, namaBaru)
        : findDirectChild(target->parent, namaBaru);
    if (duplicateCheck != nullptr && duplicateCheck != target) {
        cout << "[!] Nama \"" << namaBaru << "\" sudah digunakan oleh takson saudara sejajar.\n";
        return;
    }

    string namaLama = target->nama;
    target->nama = namaBaru;
    cout << "[OK] Berhasil mengubah [" << target->tingkat << "] \"" << namaLama
         << "\" menjadi \"" << target->nama << "\".\n";
}

// Fitur 7B: Hapus simpul target beserta seluruh subtree (Cascade Delete Post-Order)
inline void deleteTaxonNodeMenu(TaxonNode*& root, int& totalNode) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    cout << "\n--- Hapus Data Klasifikasi (Cascade Delete) ---\n";
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    cin.ignore(10000, '\n');
    string targetNama, tingkatFilter, konfirmasi;
    cout << "Masukkan nama takson yang ingin dihapus: ";
    getline(cin, targetNama);
    targetNama = trimStr(targetNama);
    if (targetNama.empty()) {
        cout << "[!] Nama takson tidak boleh kosong.\n";
        return;
    }

    cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
    getline(cin, tingkatFilter);
    tingkatFilter = trimStr(tingkatFilter);

    TaxonNode* target = searchNodeByChoice(root, targetNama, tingkatFilter, metode);
    if (target == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        return;
    }

    int akanDihapus = countSubtreeNodes(target, false);
    cout << "Takson ditemukan: [" << target->tingkat << "] " << target->nama << "\n";
    cout << "Peringatan: Menghapus simpul ini akan ikut menghapus " << akanDihapus
         << " simpul dalam subtree-nya.\n";
    cout << "Lanjutkan hapus? [y/n]: ";
    getline(cin, konfirmasi);
    if (toLowerStr(trimStr(konfirmasi)) != "y") {
        cout << "[INFO] Penghapusan dibatalkan.\n";
        return;
    }

    int terhapus = deleteSubtree(root, target); //post-order cascade delete
    totalNode -= terhapus;
    cout << "[OK] Berhasil menghapus " << terhapus << " simpul secara Post-Order Cascade Delete. "
         << "Sisa simpul aktif: " << totalNode << "\n";
}

// Menu sub-pilihan Edit & Hapus Data Klasifikasi (Fitur 8)
inline void menuEditDanHapus(TaxonNode*& root, int& totalNode) {
    int sub = 0;
    cout << "\n=== MENU EDIT & HAPUS DATA ===\n";
    cout << "1. Edit Nama Takson\n";
    cout << "2. Hapus Takson & Subtree (Cascade Delete)\n";
    cout << "Pilih aksi [1-2]: ";
    if (!(cin >> sub)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input tidak valid.\n";
        return;
    }
    if (sub == 1) {
        editTaxonNode(root);
    } else if (sub == 2) {
        deleteTaxonNodeMenu(root, totalNode);
    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
}

#endif
