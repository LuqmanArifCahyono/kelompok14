#ifndef TRAVERSAL_HELPER_H
#define TRAVERSAL_HELPER_H

#include <iostream>
#include <string>
#include "3_dfs_view.h"
#include "4_bfs_queue.h"

// Helper memilih algoritma penelusuran (1 = DFS, 2 = BFS)
// [Mekanisme: Input CLI Biasa (Non-LIFO/FIFO)]
// Membaca pilihan angka algoritma dan membersihkan buffer cin jika input bukan angka.
inline int pilihAlgoritmaTraversal() {
    int metode = 0;
    cout << "Pilih algoritma penelusuran [1 = DFS, 2 = BFS]: ";
    if (!(cin >> metode)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    return metode;
}

// Helper mencari node menggunakan metode pilihan user (DFS atau BFS)
// [Mekanisme: Router ke FIFO (BFS) atau LIFO (DFS)]
// Jika metode == 2 memanggil findNodeBFS (std::queue/FIFO), selain itu memanggil findNodeDFS (std::stack/LIFO).
inline TaxonNode* searchNodeByChoice(TaxonNode* root,
                                     const string& nama,
                                     const string& tingkatFilter,
                                     int metode) {
    if (metode == 2) {
        return findNodeBFS(root, nama, tingkatFilter);
    }
    return findNodeDFS(root, nama, tingkatFilter);
}

#endif
