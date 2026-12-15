#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include "tree_adt.h"
#include "3_dfs_view.h"
#include "4_bfs_queue.h"

// Menjalankan satu skenario benchmark DFS vs BFS pada akar pohon/sub-pohon tertentu
inline void runBenchmarkCase(const string& label,
                             TaxonNode* startNode,
                             int nodeCount,
                             const string& targetNama,
                             bool includeRootSiblings) {
    const int ITERATIONS = 1000;
    int dfsVisited = 0, dfsMaxDepth = 0;
    int bfsVisited = 0, bfsMaxQueue = 0;
    TaxonNode* dfsRes = nullptr;
    TaxonNode* bfsRes = nullptr;

    auto startDFS = chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; i++) {
        dfsRes = findNodeDFS(startNode, targetNama, dfsVisited, dfsMaxDepth, "", false, includeRootSiblings);
    }
    auto endDFS = chrono::high_resolution_clock::now();
    double avgDfsUs = chrono::duration<double, micro>(endDFS - startDFS).count() / ITERATIONS;

    auto startBFS = chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; i++) {
        bfsRes = findNodeBFS(startNode, targetNama, bfsVisited, bfsMaxQueue, "", false, includeRootSiblings);
    }
    auto endBFS = chrono::high_resolution_clock::now();
    double avgBfsUs = chrono::duration<double, micro>(endBFS - startBFS).count() / ITERATIONS;

    cout << "\n--- " << label << " (" << nodeCount << " node) ---\n";
    cout << left << setw(28) << "Metrik"
         << setw(20) << "DFS (std::stack)"
         << setw(20) << "BFS (std::queue)" << "\n";
    cout << string(68, '-') << "\n";
    cout << left << setw(28) << "Status"
         << setw(20) << (dfsRes ? "Ditemukan" : "Tidak ditemukan")
         << setw(20) << (bfsRes ? "Ditemukan" : "Tidak ditemukan") << "\n";
    cout << left << setw(28) << "Node Dikunjungi (Visited)"
         << setw(20) << dfsVisited
         << setw(20) << bfsVisited << "\n";
    cout << left << setw(28) << "Rata-rata Waktu (us)"
         << setw(20) << fixed << setprecision(3) << avgDfsUs
         << setw(20) << fixed << setprecision(3) << avgBfsUs << "\n";
    cout << left << setw(28) << "Memori Tambahan Maks"
         << setw(20) << (to_string(dfsMaxDepth) + " node (O(h))")
         << setw(20) << (to_string(bfsMaxQueue) + " node (O(w))") << "\n";
}

// Fitur 8 / Menu 9: Benchmark perbandingan performa DFS vs BFS (sub-tree vs full tree)
inline void benchmarkDFSvsBFS(TaxonNode* root, int totalNode) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    string targetNama, subtreeNama;
    cout << "\n=== BENCHMARK PERFORMA DFS vs BFS ===\n";
    cin.ignore(10000, '\n');
    cout << "Masukkan nama takson/spesies target: ";
    getline(cin, targetNama);
    targetNama = trimStr(targetNama);
    if (targetNama.empty()) {
        cout << "[!] Target pencarian tidak boleh kosong.\n";
        return;
    }

    cout << "Masukkan nama kategori sub-tree (opsional, Enter untuk lewati): ";
    getline(cin, subtreeNama);
    subtreeNama = trimStr(subtreeNama);

    if (!subtreeNama.empty()) {
        TaxonNode* subRoot = findNodeBFS(root, subtreeNama);
        if (subRoot != nullptr) {
            int subCount = countSubtreeNodes(subRoot, false);
            runBenchmarkCase("Sub-tree [" + subRoot->tingkat + ": " + subRoot->nama + "]",
                             subRoot, subCount, targetNama, false);
        } else {
            cout << "[!] Sub-tree \"" << subtreeNama << "\" tidak ditemukan, lanjut ke pohon penuh.\n";
        }
    }

    runBenchmarkCase("Pohon Penuh (Full Tree)", root, totalNode, targetNama, true);
    cout << "\nCatatan: Pengukuran waktu dirata-ratakan dari 1000 eksekusi menggunakan high_resolution_clock.\n";
    cout << "Kompleksitas Waktu Teoritis: O(|V| + |E|), Ruang DFS: O(h), Ruang BFS: O(w).\n";
}

#endif
