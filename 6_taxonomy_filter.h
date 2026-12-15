#ifndef TAXONOMY_FILTER_H
#define TAXONOMY_FILTER_H

#include <iostream>
#include <string>
#include "3_dfs_view.h"
#include "4_bfs_queue.h"
#include "traversal_helper.h"

// Menu Fitur 7: Filter Taksonomi (Daftar Spesies di Bawah Kategori via DFS / BFS)
inline void menuFilterTaksonomi(TaxonNode* root) {
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    string kategori, tingkat;
    cin.ignore(10000, '\n');
    cout << "Masukkan nama kategori klasifikasi: ";
    getline(cin, kategori);
    cout << "Filter tingkat taksonomi (opsional, Enter jika bebas): ";
    getline(cin, tingkat);

    if (metode == 1) {
        searchSpeciesDFS(root, trimStr(kategori), trimStr(tingkat));
    } else {
        searchSpeciesBFS(root, trimStr(kategori), trimStr(tingkat));
    }
}

#endif
