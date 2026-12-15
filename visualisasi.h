#ifndef VISUALISASI_H
#define VISUALISASI_H

#include <iostream>
#include "tree_adt.h"
#include "dfs_view.h"
#include "bfs_queue.h"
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
