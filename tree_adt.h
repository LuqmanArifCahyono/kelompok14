#ifndef TREE_ADT_H
#define TREE_ADT_H

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Struktur Node untuk Pohon Taksonomi (Left-Child Right-Sibling)
struct TaxonNode {
    string tingkat; // Kingdom, Filum, Kelas, Ordo, Famili, Genus, Spesies
    string nama;    // Contoh: Animalia, Chordata, Mammalia, Panthera leo
    TaxonNode* parent;      // Pointer ke induk klasifikasi
    TaxonNode* firstChild;  // Pointer ke anak pertama (sub-klasifikasi langsung)
    TaxonNode* nextSibling; // Pointer ke saudara sejajar di tingkat yang sama
};

// 1. Fungsi Alokasi Node Baru
inline TaxonNode* createNode(const string& tingkat, const string& nama) {
    TaxonNode* newNode = new TaxonNode;
    newNode->tingkat = tingkat;
    newNode->nama = nama;
    newNode->parent = nullptr;
    newNode->firstChild = nullptr;
    newNode->nextSibling = nullptr;
    return newNode;
}

// 2. Fungsi Menghubungkan Parent dengan Child (Insert Child)
inline void insertChild(TaxonNode* parent, TaxonNode* child) {
    if (parent == nullptr || child == nullptr) return;

    child->parent = parent;
    child->nextSibling = nullptr;

    // Jika parent belum memiliki anak sama sekali, jadikan sebagai firstChild
    if (parent->firstChild == nullptr) {
        parent->firstChild = child;
    } else {
        // Jika sudah punya anak, telusuri nextSibling hingga paling ujung
        TaxonNode* temp = parent->firstChild;
        while (temp->nextSibling != nullptr) {
            temp = temp->nextSibling;
        }
        temp->nextSibling = child;
    }
}

// 3. Fungsi Dealokasi Memori (Post-Order Traversal)
inline void deleteTree(TaxonNode* root) {
    if (root == nullptr) return;

    // Hapus seluruh cabang anak dan saudara terlebih dahulu secara rekursif
    deleteTree(root->firstChild);
    deleteTree(root->nextSibling);

    // Bebaskan memori node saat ini
    delete root;
}

// 4. Menghitung jumlah simpul dalam suatu pohon/sub-pohon
inline int countSubtreeNodes(TaxonNode* node, bool includeSiblings = false) {
    if (node == nullptr) return 0;
    int count = 1 + countSubtreeNodes(node->firstChild, true);
    if (includeSiblings) {
        count += countSubtreeNodes(node->nextSibling, true);
    }
    return count;
}

// 5. Menghapus satu simpul target beserta seluruh keturunannya (Cascade Delete Post-Order)
inline int deleteSubtree(TaxonNode*& root, TaxonNode* target) {
    if (root == nullptr || target == nullptr) return 0;

    // Lepaskan tautan pointer target dari parent atau root sibling-nya
    if (target->parent == nullptr) {
        if (root == target) {
            root = target->nextSibling;
        } else {
            TaxonNode* prev = root;
            while (prev != nullptr && prev->nextSibling != target) {
                prev = prev->nextSibling;
            }
            if (prev == nullptr) return 0;
            prev->nextSibling = target->nextSibling;
        }
    } else {
        TaxonNode* p = target->parent;
        if (p->firstChild == target) {
            p->firstChild = target->nextSibling;
        } else {
            TaxonNode* prev = p->firstChild;
            while (prev != nullptr && prev->nextSibling != target) {
                prev = prev->nextSibling;
            }
            if (prev == nullptr) return 0;
            prev->nextSibling = target->nextSibling;
        }
    }

    // Putuskan nextSibling agar deleteTree tidak merembet ke saudara target
    target->parent = nullptr;
    target->nextSibling = nullptr;

    int deletedCount = countSubtreeNodes(target, false);
    deleteTree(target);
    return deletedCount;
}

// 6. Helper menghapus spasi berlebih di awal/akhir string
inline string trimStr(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) {
        end--;
    }
    return s.substr(start, end - start);
}

// 7. Helper konversi string ke huruf kecil untuk perbandingan case-insensitive
inline string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

// 8. Menampilkan jalur klasifikasi lengkap dari Kingdom hingga node target via pointer parent
inline void printTaxonomyPath(TaxonNode* node) {
    if (node == nullptr) return;

    vector<TaxonNode*> path;
    TaxonNode* curr = node;
    while (curr != nullptr) {
        path.push_back(curr);
        curr = curr->parent;
    }

    cout << "\n--- Jalur Klasifikasi Lengkap ---\n";
    int step = 1;
    for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--) {
        cout << "  " << step++ << ". [" << path[i]->tingkat << "] " << path[i]->nama << "\n";
    }
    cout << "Ringkasan: ";
    for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--) {
        cout << path[i]->nama;
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

// 9. Daftar tingkatan taksonomi standar (7 level)
inline const string TINGKAT_TAKSON[7] = {
    "Kingdom", "Filum", "Kelas", "Ordo", "Famili", "Genus", "Spesies"
};

// 10. Mengembalikan indeks tingkat takson (0..6), atau -1 jika tidak valid
inline int getTingkatIndex(const string& tingkat) {
    string lower = toLowerStr(trimStr(tingkat));
    for (int i = 0; i < 7; i++) {
        if (toLowerStr(TINGKAT_TAKSON[i]) == lower) {
            return i;
        }
    }
    return -1;
}

// 11. Mencari anak langsung dari parent agar tidak membuat node duplikat
inline TaxonNode* findDirectChild(TaxonNode* parent, const string& nama) {
    if (parent == nullptr) return nullptr;
    TaxonNode* child = parent->firstChild;
    while (child != nullptr) {
        if (toLowerStr(child->nama) == toLowerStr(nama)) {
            return child;
        }
        child = child->nextSibling;
    }
    return nullptr;
}

// 12. Mencari saudara root (Kingdom) agar tidak duplikat
inline TaxonNode* findRootSibling(TaxonNode* root, const string& nama) {
    TaxonNode* curr = root;
    while (curr != nullptr) {
        if (toLowerStr(curr->nama) == toLowerStr(nama)) {
            return curr;
        }
        curr = curr->nextSibling;
    }
    return nullptr;
}

#endif
