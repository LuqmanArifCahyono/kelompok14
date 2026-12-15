#ifndef DFS_VIEW_H
#define DFS_VIEW_H

#include <string>
#include <stack>
#include <utility>
#include "tree_adt.h"

// Menampilkan seluruh hierarki pohon secara mendalam (Depth-First) menggunakan std::stack
inline void displayTreeDFS(TaxonNode* root) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    cout << "\n=== VISUALISASI HIERARKI TREE (DFS) ===\n";

    stack<pair<TaxonNode*, int>> st;
    st.push(make_pair(root, 0));

    while (!st.empty()) {
        pair<TaxonNode*, int> topItem = st.top();
        st.pop();

        TaxonNode* curr = topItem.first;
        int depth = topItem.second;

        for (int i = 0; i < depth; i++) {
            cout << "   ";
        }
        cout << "|-- [" << curr->tingkat << "] " << curr->nama << "\n";

        // Dorong sibling terlebih dahulu agar firstChild diproses lebih dulu (LIFO)
        if (curr->nextSibling != nullptr) {
            st.push(make_pair(curr->nextSibling, depth));
        }
        if (curr->firstChild != nullptr) {
            st.push(make_pair(curr->firstChild, depth + 1));
        }
    }
}

// Pencarian simpul menggunakan DFS iteratif (std::stack) dengan metrik visited & maxStackSize
inline TaxonNode* findNodeDFS(TaxonNode* root,
                              const string& nama,
                              int& visited,
                              int& maxStackSize,
                              const string& tingkatFilter = "",
                              bool printTrace = false,
                              bool includeRootSiblings = true) {
    visited = 0;
    maxStackSize = 0;
    if (root == nullptr || nama.empty()) return nullptr;

    string targetLower = toLowerStr(nama);
    string tingkatLower = toLowerStr(tingkatFilter);

    stack<pair<TaxonNode*, int>> st;
    st.push(make_pair(root, 1));
    maxStackSize = 1;

    while (!st.empty()) {
        pair<TaxonNode*, int> topItem = st.top();
        st.pop();

        TaxonNode* curr = topItem.first;
        int depth = topItem.second;
        visited++;

        if (printTrace) {
            cout << "  [DFS Kedalaman " << (depth - 1) << "] Mengunjungi: ["
                 << curr->tingkat << "] " << curr->nama << "\n";
        }

        bool nameMatch = (toLowerStr(curr->nama) == targetLower);
        bool levelMatch = (tingkatLower.empty() || toLowerStr(curr->tingkat) == tingkatLower);
        if (nameMatch && levelMatch) {
            return curr;
        }

        // Dorong nextSibling lebih dulu agar firstChild berada di puncak stack
        if ((depth > 1 || includeRootSiblings) && curr->nextSibling != nullptr) {
            st.push(make_pair(curr->nextSibling, depth));
        }
        if (curr->firstChild != nullptr) {
            st.push(make_pair(curr->firstChild, depth + 1));
        }
        if (static_cast<int>(st.size()) > maxStackSize) {
            maxStackSize = static_cast<int>(st.size());
        }
    }

    return nullptr;
}

// Overload sederhana untuk pencarian simpul DFS tanpa parameter metrik
inline TaxonNode* findNodeDFS(TaxonNode* root, const string& nama, const string& tingkatFilter = "") {
    int visited = 0;
    int maxStackSize = 0;
    return findNodeDFS(root, nama, visited, maxStackSize, tingkatFilter, false);
}

// Fitur 4: Pencarian DFS dengan jejak penelusuran mendalam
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
    int maxStackSize = 0;
    TaxonNode* result = findNodeDFS(root, targetNama, visited, maxStackSize, tingkatFilter, true);

    if (result == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        cout << "Statistik DFS -> Node dikunjungi: " << visited
             << ", Ukuran stack maks: " << maxStackSize << "\n";
        return;
    }

    cout << "[OK] Ditemukan: [" << result->tingkat << "] " << result->nama << "\n";
    cout << "Statistik DFS -> Node dikunjungi: " << visited
         << ", Ukuran stack maks: " << maxStackSize << "\n";
    printTaxonomyPath(result);
}

// Menu CLI Fitur 4: Input target lalu jalankan pencarian DFS dengan trace
inline void menuSearchDFS(TaxonNode* root) {
    string target, tingkat;
    cin.ignore(10000, '\n');
    cout << "Masukkan nama takson yang dicari (DFS): ";
    getline(cin, target);
    cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
    getline(cin, tingkat);
    searchNodeWithTraceDFS(root, trimStr(target), trimStr(tingkat));
}

// Fitur 6: Pencarian Spesies dan Jalur Klasifikasinya menggunakan DFS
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
    int maxStackSize = 0;
    TaxonNode* target = findNodeDFS(root, namaSpesies, visited, maxStackSize, "Spesies", false);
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

// Helper iteratif (std::stack) untuk mengumpulkan simpul tingkat "Spesies" pada sub-pohon
inline void collectSpeciesDFS(TaxonNode* startChild, int& count) {
    if (startChild == nullptr) return;

    stack<TaxonNode*> st;
    st.push(startChild);

    while (!st.empty()) {
        TaxonNode* node = st.top();
        st.pop();

        if (toLowerStr(node->tingkat) == "spesies") {
            count++;
            cout << "  " << count << ". " << node->nama
                 << " (Genus: " << (node->parent ? node->parent->nama : "-") << ")\n";
        }

        if (node->nextSibling != nullptr) {
            st.push(node->nextSibling);
        }
        if (node->firstChild != nullptr) {
            st.push(node->firstChild);
        }
    }
}

// Fitur 7: Filter taksonomi (menampilkan seluruh spesies di bawah kategori) menggunakan DFS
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
