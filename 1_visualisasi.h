#ifndef VISUALISASI_H
#define VISUALISASI_H

#include <iostream>
#include "tree_adt.h"
#include "3_dfs_view.h"
#include "4_bfs_queue.h"
#include "traversal_helper.h"

// Menu Fitur 1: Visualisasi Tree (pilih DFS berindentasi atau BFS per level)
inline void menuVisualisasiTree(TaxonNode* root) {
    int metode = pilihAlgoritmaTraversal();
    if (metode == 1) {
        displayTreeDFS(root);
    } else if (metode == 2) {
        displayLevelBFS(root);
    } else {
        cout << "[!] Pilihan algoritma tidak valid.\n";
    }
}

#endif
