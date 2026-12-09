#ifndef DFS_VIEW_H
#define DFS_VIEW_H

#include <string>
#include "tree_adt.h"

// Helper rekursif untuk menampilkan hierarki pohon secara mendalam (Depth-First)
inline void displayTreeDFSRecursive(TaxonNode* node, int depth) {
    TaxonNode* curr = node;
    while (curr != nullptr) {
        for (int i = 0; i < depth; i++) {
            cout << "   ";
        }
        cout << "|-- [" << curr->tingkat << "] " << curr->nama << "\n";

        displayTreeDFSRecursive(curr->firstChild, depth + 1);
        curr = curr->nextSibling;
    }
}

// Menampilkan seluruh hierarki pohon secara mendalam (Depth-First)
inline void displayTreeDFS(TaxonNode* root) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    cout << "\n=== VISUALISASI HIERARKI TREE (DFS) ===\n";
    displayTreeDFSRecursive(root, 0);
}

// Helper rekursif pencarian DFS (menelusuri firstChild sedalam mungkin, lalu backtrack ke nextSibling)
inline TaxonNode* findNodeDFSRecursive(TaxonNode* node,
                                       const string& targetLower,
                                       const string& tingkatLower,
                                       int depth,
                                       int& visited,
                                       int& maxDepth,
                                       bool printTrace,
                                       bool traverseSiblings = true) {
    TaxonNode* curr = node;
    while (curr != nullptr) {
        visited++;
        if (depth > maxDepth) {
            maxDepth = depth;
        }

        if (printTrace) {
            cout << "  [DFS Kedalaman " << (depth - 1) << "] Mengunjungi: ["
                 << curr->tingkat << "] " << curr->nama << "\n";
        }

        bool nameMatch = (toLowerStr(curr->nama) == targetLower);
        bool levelMatch = (tingkatLower.empty() || toLowerStr(curr->tingkat) == tingkatLower);
        if (nameMatch && levelMatch) {
            return curr;
        }

        TaxonNode* found = findNodeDFSRecursive(
            curr->firstChild, targetLower, tingkatLower, depth + 1, visited, maxDepth, printTrace, true
        );
        if (found != nullptr) {
            return found;
        }

        if (!traverseSiblings) break;
        curr = curr->nextSibling;
    }
    return nullptr;
}

// Pencarian simpul menggunakan DFS dengan metrik visited & maxDepth
inline TaxonNode* findNodeDFS(TaxonNode* root,
                              const string& nama,
                              int& visited,
                              int& maxDepth,
                              const string& tingkatFilter = "",
                              bool printTrace = false,
                              bool includeRootSiblings = true) {
    visited = 0;
    maxDepth = 0;
    if (root == nullptr || nama.empty()) return nullptr;

    return findNodeDFSRecursive(
        root, toLowerStr(nama), toLowerStr(tingkatFilter), 1, visited, maxDepth, printTrace, includeRootSiblings
    );
}

// Overload sederhana untuk pencarian simpul DFS tanpa parameter metrik
inline TaxonNode* findNodeDFS(TaxonNode* root, const string& nama, const string& tingkatFilter = "") {
    int visited = 0;
    int maxDepth = 0;
    return findNodeDFS(root, nama, visited, maxDepth, tingkatFilter, false);
}

// Fitur 3: Pencarian DFS dengan jejak penelusuran mendalam
inline void searchNodeWithTraceDFS(TaxonNode* root, const string& targetNama, const string& tingkatFilter = "") {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    if (targetNama.empty()) {
        cout << "[!] Nama takson yang dicari tidak boleh kosong.\n";
        return;
    }

    cout << "\n=== PROSES PENCARIAN DFS UNTUK \"" << targetNama << "\" ===\n";
    int visited = 0;
    int maxDepth = 0;
    TaxonNode* result = findNodeDFS(root, targetNama, visited, maxDepth, tingkatFilter, true);

    if (result == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        cout << "Statistik DFS -> Node dikunjungi: " << visited
             << ", Kedalaman tumpukan maks: " << maxDepth << "\n";
        return;
    }

    cout << "[OK] Ditemukan: [" << result->tingkat << "] " << result->nama << "\n";
    cout << "Statistik DFS -> Node dikunjungi: " << visited
         << ", Kedalaman tumpukan maks: " << maxDepth << "\n";
    printTaxonomyPath(result);
}

// Fitur 5: Pencarian Spesies dan Jalur Klasifikasinya menggunakan DFS
inline void searchSpeciesPathDFS(TaxonNode* root, const string& namaSpesies) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    if (namaSpesies.empty()) {
        cout << "[!] Nama spesies tidak boleh kosong.\n";
        return;
    }

    int visited = 0;
    int maxDepth = 0;
    TaxonNode* target = findNodeDFS(root, namaSpesies, visited, maxDepth, "Spesies", false);
    if (target == nullptr) {
        TaxonNode* otherLevel = findNodeDFS(root, namaSpesies, "");
        if (otherLevel != nullptr) {
            cout << "[!] \"" << namaSpesies << "\" ditemukan pada tingkat ["
                 << otherLevel->tingkat << "], bukan Spesies.\n";
        } else {
            cout << "[!] Spesies \"" << namaSpesies << "\" tidak ditemukan.\n";
        }
        return;
    }

    cout << "\n=== HASIL PENCARIAN SPESIES (DFS) ===\n";
    cout << "Spesies ditemukan: " << target->nama
         << " (Node dikunjungi: " << visited << ")\n";
    printTaxonomyPath(target);
}

// Helper rekursif untuk mengumpulkan simpul tingkat "Spesies" pada sub-pohon
inline void collectSpeciesDFS(TaxonNode* node, int& count) {
    if (node == nullptr) return;

    if (toLowerStr(node->tingkat) == "spesies") {
        count++;
        cout << "  " << count << ". " << node->nama
             << " (Genus: " << (node->parent ? node->parent->nama : "-") << ")\n";
    }

    collectSpeciesDFS(node->firstChild, count);
    collectSpeciesDFS(node->nextSibling, count);
}

// Fitur 6: Filter taksonomi (menampilkan seluruh spesies di bawah kategori) menggunakan DFS
inline void searchSpeciesDFS(TaxonNode* root, const string& kategori, const string& tingkatFilter = "") {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    if (kategori.empty()) {
        cout << "[!] Nama kategori taksonomi tidak boleh kosong.\n";
        return;
    }

    TaxonNode* target = findNodeDFS(root, kategori, tingkatFilter);
    if (target == nullptr) {
        cout << "[!] Kategori taksonomi \"" << kategori << "\" tidak ditemukan.\n";
        return;
    }

    cout << "\n=== HASIL FILTER SPESIES (DFS) UNTUK [" << target->tingkat
         << ": " << target->nama << "] ===\n";

    int count = 0;
    if (toLowerStr(target->tingkat) == "spesies") {
        count = 1;
        cout << "  1. " << target->nama
             << " (Genus: " << (target->parent ? target->parent->nama : "-") << ")\n";
    } else {
        // Mulai dari firstChild agar tidak merembet ke nextSibling kategori induk
        collectSpeciesDFS(target->firstChild, count);
    }

    if (count == 0) {
        cout << "  (Belum ada data spesies di bawah kategori ini)\n";
    } else {
        cout << "Total ditemukan: " << count << " spesies.\n";
    }
}

#endif
