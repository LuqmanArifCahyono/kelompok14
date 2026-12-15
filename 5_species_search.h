#ifndef SPECIES_SEARCH_H
#define SPECIES_SEARCH_H

#include <iostream>
#include <string>
#include "3_dfs_view.h"
#include "4_bfs_queue.h"
#include "traversal_helper.h"

// Menu Fitur 6: Pencarian Spesies & Jalur Klasifikasi (DFS / BFS)
inline void menuPencarianSpesies(TaxonNode* root) {
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    string spesies;
    cin.ignore(10000, '\n');
    cout << "Masukkan nama spesies yang dicari: ";
    getline(cin, spesies);
    spesies = trimStr(spesies);

    if (metode == 1) {
        searchSpeciesPathDFS(root, spesies);
    } else {
        searchSpeciesPathBFS(root, spesies);
    }
}

#endif
