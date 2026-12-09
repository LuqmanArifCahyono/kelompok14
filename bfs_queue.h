#ifndef BFS_QUEUE_H
#define BFS_QUEUE_H

#include <string>
#include "tree_adt.h"

struct QueueNode {
    TaxonNode* treeNode;
    int level;
    QueueNode* next;
};

struct TaxonQueue {
    QueueNode* front;
    QueueNode* rear;
    int size;
};

inline void initQueue(TaxonQueue& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

inline bool isEmpty(const TaxonQueue& q) {
    return q.front == nullptr;
}

inline TaxonNode* peekQueue(const TaxonQueue& q) {
    if (isEmpty(q)) return nullptr;
    return q.front->treeNode;
}

inline void enqueue(TaxonQueue& q, TaxonNode* node, int level = 0) {
    if (node == nullptr) return;
    QueueNode* newQNode = new QueueNode;
    newQNode->treeNode = node;
    newQNode->level = level;
    newQNode->next = nullptr;

    if (isEmpty(q)) {
        q.front = newQNode;
        q.rear = newQNode;
    } else {
        q.rear->next = newQNode;
        q.rear = newQNode;
    }
    q.size++;
}

inline TaxonNode* dequeue(TaxonQueue& q, int& levelOut) {
    if (isEmpty(q)) return nullptr;
    QueueNode* temp = q.front;
    TaxonNode* data = temp->treeNode;
    levelOut = temp->level;

    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete temp;
    q.size--;
    return data;
}

// Membersihkan sisa elemen queue untuk mencegah memory leak saat early exit
inline void clearQueue(TaxonQueue& q) {
    int dummyLevel = 0;
    while (!isEmpty(q)) {
        dequeue(q, dummyLevel);
    }
}

// Menampilkan seluruh isi pohon secara melebar per tingkat (Level-Order BFS)
inline void displayLevelBFS(TaxonNode* root) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    cout << "\n=== VISUALISASI HIERARKI PER LEVEL (BFS) ===\n";

    TaxonQueue q;
    initQueue(q);

    // Masukkan seluruh root (jika ada lebih dari 1 Kingdom)
    TaxonNode* currRoot = root;
    while (currRoot != nullptr) {
        enqueue(q, currRoot, 0);
        currRoot = currRoot->nextSibling;
    }

    int currentLevel = -1;
    while (!isEmpty(q)) {
        int lvl = 0;
        TaxonNode* curr = dequeue(q, lvl);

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
            enqueue(q, child, lvl + 1);
            child = child->nextSibling;
        }
    }
}

// Pencarian simpul menggunakan BFS dengan metrik visited & maxQueueSize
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

    TaxonQueue q;
    initQueue(q);

    if (includeRootSiblings) {
        TaxonNode* currRoot = root;
        while (currRoot != nullptr) {
            enqueue(q, currRoot, 0);
            currRoot = currRoot->nextSibling;
        }
    } else {
        enqueue(q, root, 0);
    }
    if (q.size > maxQueueSize) {
        maxQueueSize = q.size;
    }

    TaxonNode* result = nullptr;
    while (!isEmpty(q)) {
        int lvl = 0;
        TaxonNode* curr = dequeue(q, lvl);
        visited++;

        if (printTrace) {
            cout << "  [BFS Level " << lvl << "] Mengunjungi: ["
                 << curr->tingkat << "] " << curr->nama << "\n";
        }

        bool nameMatch = (toLowerStr(curr->nama) == targetLower);
        bool levelMatch = (tingkatLower.empty() || toLowerStr(curr->tingkat) == tingkatLower);
        if (nameMatch && levelMatch) {
            result = curr;
            break;
        }

        TaxonNode* child = curr->firstChild;
        while (child != nullptr) {
            enqueue(q, child, lvl + 1);
            child = child->nextSibling;
        }
        if (q.size > maxQueueSize) {
            maxQueueSize = q.size;
        }
    }

    clearQueue(q);
    return result;
}

// Overload sederhana untuk pencarian simpul BFS tanpa parameter metrik
inline TaxonNode* findNodeBFS(TaxonNode* root, const string& targetNama, const string& tingkatFilter = "") {
    int visited = 0;
    int maxQueueSize = 0;
    return findNodeBFS(root, targetNama, visited, maxQueueSize, tingkatFilter, false);
}

// Fitur 4: Pencarian BFS dengan jejak penelusuran level-order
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

// Fitur 5: Pencarian Spesies dan Jalur Klasifikasinya menggunakan BFS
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

// Fitur 6: Filter taksonomi (menampilkan seluruh spesies di bawah kategori) menggunakan BFS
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

    TaxonQueue q;
    initQueue(q);
    enqueue(q, target, 0);

    int count = 0;
    while (!isEmpty(q)) {
        int lvl = 0;
        TaxonNode* curr = dequeue(q, lvl);

        if (toLowerStr(curr->tingkat) == "spesies") {
            count++;
            cout << "  " << count << ". " << curr->nama
                 << " (Genus: " << (curr->parent ? curr->parent->nama : "-") << ")\n";
        }

        TaxonNode* child = curr->firstChild;
        while (child != nullptr) {
            enqueue(q, child, lvl + 1);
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
