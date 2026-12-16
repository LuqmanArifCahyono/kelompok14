#ifndef BFS_QUEUE_H
#define BFS_QUEUE_H

#include <string>
#include <queue>
#include <utility>
#include "tree_adt.h"

// Menampilkan seluruh isi pohon secara melebar per tingkat (Level-Order BFS) menggunakan std::queue
// [Mekanisme: std::queue - FIFO (First In, First Out)]
// Semua root masuk ke antrean di level 0; tiap 1 node keluar dari depan (front/pop), seluruh anaknya
// masuk ke belakang antrean (lvl + 1) sehingga tiap level dicetak tuntas sebelum turun ke level berikutnya.
inline void displayLevelBFS(TaxonNode* root) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    cout << "\n=== VISUALISASI HIERARKI PER LEVEL (BFS) ===\n";

    queue<pair<TaxonNode*, int>> q;

    // Masukkan seluruh root (jika ada lebih dari 1 Kingdom)
    TaxonNode* currRoot = root;
    while (currRoot != nullptr) {
        q.push(make_pair(currRoot, 0));
        currRoot = currRoot->nextSibling;
    }

    int currentLevel = -1;
    while (!q.empty()) {
        pair<TaxonNode*, int> frontItem = q.front();
        q.pop();

        TaxonNode* curr = frontItem.first;
        int lvl = frontItem.second;

        if (lvl != currentLevel) {
            currentLevel = lvl;
            cout << "\n[Level " << currentLevel << " - " << curr->tingkat << "]\n";
        }
        cout << "  -> " << curr->nama;
        if (curr->parent != nullptr) {
            cout << " (Induk: " << curr->parent->nama << ")";
        }
        cout << "\n";

        // Masukkan semua anak langsung ke dalam antrean
        TaxonNode* child = curr->firstChild;
        while (child != nullptr) {
            q.push(make_pair(child, lvl + 1));
            child = child->nextSibling;
        }
    }
}

// Pencarian simpul menggunakan BFS (std::queue) dengan metrik visited & maxQueueSize
// [Mekanisme: std::queue - FIFO (First In, First Out)]
// Memeriksa seluruh simpul pada level yang sama lebih dulu sebelum turun ke level berikutnya,
// lalu berhenti dan mengembalikan node saat nama & filter tingkat cocok.
inline TaxonNode* findNodeBFS(TaxonNode* root,
                              const string& targetNama,
                              int& visited,
                              int& maxQueueSize,
                              const string& tingkatFilter = "",
                              bool printTrace = false,
                              bool includeRootSiblings = true) {
    visited = 0;
    maxQueueSize = 0;
    if (root == nullptr || targetNama.empty()) return nullptr;

    string targetLower = toLowerStr(targetNama);
    string tingkatLower = toLowerStr(tingkatFilter);

    queue<pair<TaxonNode*, int>> q;

    if (includeRootSiblings) {
        TaxonNode* currRoot = root;
        while (currRoot != nullptr) {
            q.push(make_pair(currRoot, 0));
            currRoot = currRoot->nextSibling;
        }
    } else {
        q.push(make_pair(root, 0));
    }
    if (static_cast<int>(q.size()) > maxQueueSize) {
        maxQueueSize = static_cast<int>(q.size());
    }

    while (!q.empty()) {
        pair<TaxonNode*, int> frontItem = q.front();
        q.pop();

        TaxonNode* curr = frontItem.first;
        int lvl = frontItem.second;
        visited++;

        if (printTrace) {
            cout << "  [BFS Level " << lvl << "] Mengunjungi: ["
                 << curr->tingkat << "] " << curr->nama << "\n";
        }

        bool nameMatch = (toLowerStr(curr->nama) == targetLower);
        bool levelMatch = (tingkatLower.empty() || toLowerStr(curr->tingkat) == tingkatLower);
        if (nameMatch && levelMatch) {
            return curr;
        }

        TaxonNode* child = curr->firstChild;
        while (child != nullptr) {
            q.push(make_pair(child, lvl + 1));
            child = child->nextSibling;
        }
        if (static_cast<int>(q.size()) > maxQueueSize) {
            maxQueueSize = static_cast<int>(q.size());
        }
    }

    return nullptr;
}

// Overload sederhana untuk pencarian simpul BFS tanpa parameter metrik
// [Mekanisme: Wrapper std::queue - FIFO (First In, First Out)]
// Memanggil findNodeBFS utama dengan menonaktifkan trace output.
inline TaxonNode* findNodeBFS(TaxonNode* root, const string& targetNama, const string& tingkatFilter = "") {
    int visited = 0;
    int maxQueueSize = 0;
    return findNodeBFS(root, targetNama, visited, maxQueueSize, tingkatFilter, false);
}

// Fitur 5: Pencarian BFS dengan jejak penelusuran level-order
// [Mekanisme: Memanggil findNodeBFS -> std::queue (FIFO)]
// Menampilkan jejak kunjungan tiap level, total node dikunjungi, ukuran antrean maks, dan jalur lengkap.
inline void searchNodeWithTraceBFS(TaxonNode* root, const string& targetNama, const string& tingkatFilter = "") {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    if (targetNama.empty()) {
        cout << "[!] Nama takson yang dicari tidak boleh kosong.\n";
        return;
    }

    cout << "\n=== PROSES PENCARIAN BFS UNTUK \"" << targetNama << "\" ===\n";
    int visited = 0;
    int maxQueueSize = 0;
    TaxonNode* result = findNodeBFS(root, targetNama, visited, maxQueueSize, tingkatFilter, true);

    if (result == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        cout << "Statistik BFS -> Node dikunjungi: " << visited
             << ", Ukuran antrean maks: " << maxQueueSize << "\n";
        return;
    }

    cout << "[OK] Ditemukan: [" << result->tingkat << "] " << result->nama << "\n";
    cout << "Statistik BFS -> Node dikunjungi: " << visited
         << ", Ukuran antrean maks: " << maxQueueSize << "\n";
    printTaxonomyPath(result);
}

// Menu CLI Fitur 5: Input target lalu jalankan pencarian BFS dengan trace
// [Mekanisme: Input CLI -> searchNodeWithTraceBFS (std::queue / FIFO)]
// Membaca nama target dan filter tingkat opsional, lalu menjalankan pencarian BFS berjejak.
inline void menuSearchBFS(TaxonNode* root) {
    string target, tingkat;
    cin.ignore(10000, '\n');
    cout << "Masukkan nama takson yang dicari (BFS): ";
    getline(cin, target);
    cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
    getline(cin, tingkat);
    searchNodeWithTraceBFS(root, trimStr(target), trimStr(tingkat));
}

// Fitur 6: Pencarian Spesies dan Jalur Klasifikasinya menggunakan BFS
// [Mekanisme: std::queue - FIFO (findNodeBFS) + Bottom-Up Pointer (printTaxonomyPath)]
// Mencari target khusus pada tingkat "Spesies" dengan BFS (FIFO), lalu melacak induknya ke atas.
inline void searchSpeciesPathBFS(TaxonNode* root, const string& namaSpesies) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    if (namaSpesies.empty()) {
        cout << "[!] Nama spesies tidak boleh kosong.\n";
        return;
    }

    int visited = 0;
    int maxQueueSize = 0;
    TaxonNode* target = findNodeBFS(root, namaSpesies, visited, maxQueueSize, "Spesies", false);
    if (target == nullptr) {
        TaxonNode* otherLevel = findNodeBFS(root, namaSpesies, "");
        if (otherLevel != nullptr) {
            cout << "[!] \"" << namaSpesies << "\" ditemukan pada tingkat ["
                 << otherLevel->tingkat << "], bukan Spesies.\n";
        } else {
            cout << "[!] Spesies \"" << namaSpesies << "\" tidak ditemukan.\n";
        }
        return;
    }

    cout << "\n=== HASIL PENCARIAN SPESIES (BFS) ===\n";
    cout << "Spesies ditemukan: " << target->nama
         << " (Node dikunjungi: " << visited << ")\n";
    printTaxonomyPath(target);
}

// Fitur 7: Filter taksonomi (menampilkan seluruh spesies di bawah kategori) menggunakan BFS
// [Mekanisme: std::queue - FIFO (First In, First Out)]
// Mencari node kategori dengan findNodeBFS (FIFO), lalu menyapu seluruh subtree di bawahnya
// memakai antrean FIFO untuk mencetak semua simpul bertingkat "Spesies".
inline void searchSpeciesBFS(TaxonNode* root, const string& kategori, const string& tingkatFilter = "") {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }
    if (kategori.empty()) {
        cout << "[!] Nama kategori taksonomi tidak boleh kosong.\n";
        return;
    }

    TaxonNode* target = findNodeBFS(root, kategori, tingkatFilter);
    if (target == nullptr) {
        cout << "[!] Kategori taksonomi \"" << kategori << "\" tidak ditemukan.\n";
        return;
    }

    cout << "\n=== HASIL FILTER SPESIES (BFS) UNTUK [" << target->tingkat
         << ": " << target->nama << "] ===\n";

    queue<pair<TaxonNode*, int>> q;
    q.push(make_pair(target, 0));

    int count = 0;
    while (!q.empty()) {
        pair<TaxonNode*, int> frontItem = q.front();
        q.pop();

        TaxonNode* curr = frontItem.first;
        int lvl = frontItem.second;

        if (toLowerStr(curr->tingkat) == "spesies") {
            count++;
            cout << "  " << count << ". " << curr->nama
                 << " (Genus: " << (curr->parent ? curr->parent->nama : "-") << ")\n";
        }

        TaxonNode* child = curr->firstChild;
        while (child != nullptr) {
            q.push(make_pair(child, lvl + 1));
            child = child->nextSibling;
        }
    }

    if (count == 0) {
        cout << "  (Belum ada data spesies di bawah kategori ini)\n";
    } else {
        cout << "Total ditemukan: " << count << " spesies.\n";
    }
}

#endif
