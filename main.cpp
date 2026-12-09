#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <chrono>
#include <iomanip>
#include "tree_adt.h"
#include "dfs_view.h"
#include "bfs_queue.h"

using namespace std;

const string TINGKAT_TAKSON[7] = {
    "Kingdom", "Filum", "Kelas", "Ordo", "Famili", "Genus", "Spesies"
};

// Mengembalikan indeks tingkat takson (0..6), atau -1 jika tidak valid
int getTingkatIndex(const string& tingkat) {
    string lower = toLowerStr(trimStr(tingkat));
    for (int i = 0; i < 7; i++) {
        if (toLowerStr(TINGKAT_TAKSON[i]) == lower) {
            return i;
        }
    }
    return -1;
}

// Helper menghapus tanda kutip ganda di awal/akhir cell CSV (jika ada)
string stripQuotes(string s) {
    s = trimStr(s);
    if (s.size() >= 2 && s[0] == '"' && s[s.size() - 1] == '"') {
        return trimStr(s.substr(1, s.size() - 2));
    }
    return s;
}

// Mencari anak langsung dari parent agar tidak membuat node duplikat
TaxonNode* findDirectChild(TaxonNode* parent, const string& nama) {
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

// Mencari saudara root (Kingdom) agar tidak duplikat
TaxonNode* findRootSibling(TaxonNode* root, const string& nama) {
    TaxonNode* curr = root;
    while (curr != nullptr) {
        if (toLowerStr(curr->nama) == toLowerStr(nama)) {
            return curr;
        }
        curr = curr->nextSibling;
    }
    return nullptr;
}

// Menyisipkan 1 jalur taksonomi lengkap (7 tingkat) menggunakan createNode & insertChild
void insertTaxonPath(TaxonNode*& root, const string data[7], int& totalNode) {
    TaxonNode* current = nullptr;

    // Level 0: Kingdom (Root atau sibling dari Root)
    if (root == nullptr) {
        root = createNode(TINGKAT_TAKSON[0], data[0]);
        totalNode++;
        current = root;
    } else {
        TaxonNode* temp = root;
        TaxonNode* prev = nullptr;
        while (temp != nullptr) {
            if (toLowerStr(temp->nama) == toLowerStr(data[0])) {
                current = temp;
                break;
            }
            prev = temp;
            temp = temp->nextSibling;
        }
        if (current == nullptr) {
            current = createNode(TINGKAT_TAKSON[0], data[0]);
            totalNode++;
            prev->nextSibling = current;
        }
    }

    // Level 1 s.d. 6: Filum hingga Spesies
    for (int i = 1; i < 7; i++) {
        TaxonNode* existing = findDirectChild(current, data[i]);
        if (existing == nullptr) {
            TaxonNode* newChild = createNode(TINGKAT_TAKSON[i], data[i]);
            insertChild(current, newChild);
            totalNode++;
            current = newChild;
        } else {
            current = existing;
        }
    }
}

// Helper memilih algoritma penelusuran (1 = DFS, 2 = BFS)
int pilihAlgoritmaTraversal() {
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
TaxonNode* searchNodeByChoice(TaxonNode* root, const string& nama, const string& tingkatFilter, int metode) {
    if (metode == 2) {
        return findNodeBFS(root, nama, tingkatFilter);
    }
    return findNodeDFS(root, nama, tingkatFilter);
}

// Fitur 2A: Menambah 1 node klasifikasi di bawah induk tertentu (sesuai rancangan Bab 3.2)
void inputChildNode(TaxonNode*& root, int& totalNode) {
    cout << "\n--- Tambah 1 Node Klasifikasi (Insert Child) ---\n";
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    cin.ignore(10000, '\n');
    string namaInduk, tingkatInduk, namaBaru, tingkatBaru;
    cout << "Masukkan nama simpul induk (atau 'ROOT' untuk tambah Kingdom baru): ";
    getline(cin, namaInduk);
    namaInduk = trimStr(namaInduk);

    if (namaInduk.empty()) {
        cout << "[!] Nama simpul induk tidak boleh kosong.\n";
        return;
    }

    // Kasus khusus: menambah Kingdom baru di tingkat teratas
    if (toLowerStr(namaInduk) == "root") {
        cout << "Masukkan nama Kingdom baru: ";
        getline(cin, namaBaru);
        namaBaru = trimStr(namaBaru);
        if (namaBaru.empty()) {
            cout << "[!] Nama Kingdom tidak boleh kosong.\n";
            return;
        }
        if (findRootSibling(root, namaBaru) != nullptr) {
            cout << "[!] Kingdom \"" << namaBaru << "\" sudah ada.\n";
            return;
        }
        TaxonNode* newKingdom = createNode(TINGKAT_TAKSON[0], namaBaru);
        if (root == nullptr) {
            root = newKingdom;
        } else {
            TaxonNode* tail = root;
            while (tail->nextSibling != nullptr) tail = tail->nextSibling;
            tail->nextSibling = newKingdom;
        }
        totalNode++;
        cout << "[OK] Kingdom \"" << namaBaru << "\" berhasil ditambahkan. Total simpul: " << totalNode << "\n";
        return;
    }

    if (root == nullptr) {
        cout << "[!] Pohon masih kosong. Gunakan 'ROOT' atau tambah jalur lengkap terlebih dahulu.\n";
        return;
    }

    cout << "Filter tingkat simpul induk (opsional, Enter jika bebas): ";
    getline(cin, tingkatInduk);
    tingkatInduk = trimStr(tingkatInduk);

    TaxonNode* parentNode = searchNodeByChoice(root, namaInduk, tingkatInduk, metode);
    if (parentNode == nullptr) {
        cout << "[!] Simpul induk \"" << namaInduk << "\" tidak ditemukan.\n";
        return;
    }

    int parentLevel = getTingkatIndex(parentNode->tingkat);
    if (parentLevel == -1 || parentLevel >= 6) {
        cout << "[!] Tidak dapat menambah anak di bawah tingkat [" << parentNode->tingkat << "].\n";
        return;
    }

    string expectedChildLevel = TINGKAT_TAKSON[parentLevel + 1];
    cout << "Simpul induk ditemukan: [" << parentNode->tingkat << "] " << parentNode->nama << "\n";
    cout << "Tingkat takson anak yang diharapkan: " << expectedChildLevel << "\n";
    cout << "Masukkan tingkat takson simpul baru (Enter untuk '" << expectedChildLevel << "'): ";
    getline(cin, tingkatBaru);
    tingkatBaru = trimStr(tingkatBaru);
    if (tingkatBaru.empty()) {
        tingkatBaru = expectedChildLevel;
    } else if (toLowerStr(tingkatBaru) != toLowerStr(expectedChildLevel)) {
        cout << "[!] Tingkatan tidak valid! Di bawah [" << parentNode->tingkat
             << "] harus berupa [" << expectedChildLevel << "].\n";
        return;
    }

    cout << "Masukkan nama " << expectedChildLevel << " baru: ";
    getline(cin, namaBaru);
    namaBaru = trimStr(namaBaru);
    if (namaBaru.empty()) {
        cout << "[!] Nama simpul baru tidak boleh kosong.\n";
        return;
    }

    if (findDirectChild(parentNode, namaBaru) != nullptr) {
        cout << "[!] Data duplikat: \"" << namaBaru << "\" sudah ada di bawah " << parentNode->nama << ".\n";
        return;
    }

    TaxonNode* newNode = createNode(expectedChildLevel, namaBaru);
    insertChild(parentNode, newNode);
    totalNode++;

    cout << "[OK] Simpul [" << newNode->tingkat << "] " << newNode->nama
         << " berhasil ditambahkan di bawah [" << parentNode->tingkat << "] " << parentNode->nama
         << ". Total simpul: " << totalNode << "\n";
}

// Fitur 2B: Input jalur taksonomi lengkap (7 tingkat) dari pengguna via CLI
void inputTaksonBaru(TaxonNode*& root, int& totalNode) {
    string data[7];
    cout << "\n--- Tambah Jalur Taksonomi Lengkap (7 Tingkat) ---\n";
    cin.ignore(10000, '\n');
    for (int i = 0; i < 7; i++) {
        cout << "Masukkan " << TINGKAT_TAKSON[i] << " : ";
        getline(cin, data[i]);
        data[i] = trimStr(data[i]);
        if (data[i].empty()) {
            cout << "[!] Input " << TINGKAT_TAKSON[i] << " tidak boleh kosong. Penambahan dibatalkan.\n";
            return;
        }
    }
    insertTaxonPath(root, data, totalNode);

    TaxonNode* curr = findRootSibling(root, data[0]);
    for (int i = 1; i < 7 && curr != nullptr; i++) {
        curr = findDirectChild(curr, data[i]);
    }
    if (curr != nullptr) {
        cout << "[OK] Simpul akhir tersimpan: [" << curr->tingkat << "] " << curr->nama
             << " (Parent: " << (curr->parent ? curr->parent->nama : "-") << ")\n";
    }
    cout << "[OK] Klasifikasi berhasil diproses! Total simpul saat ini: "
         << totalNode << " node.\n";
}

// Menu sub-pilihan Tambah Data Klasifikasi (Fitur 2)
void menuTambahData(TaxonNode*& root, int& totalNode) {
    int sub = 0;
    cout << "\n=== MENU TAMBAH DATA KLASIFIKASI ===\n";
    cout << "1. Tambah 1 Node di Bawah Simpul Induk (Insert Child)\n";
    cout << "2. Tambah Jalur Taksonomi Lengkap (Kingdom s.d. Spesies)\n";
    cout << "Pilih mode [1-2]: ";
    if (!(cin >> sub)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input tidak valid.\n";
        return;
    }
    if (sub == 1) {
        inputChildNode(root, totalNode);
    } else if (sub == 2) {
        inputTaksonBaru(root, totalNode);
    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
}

// Fitur 7A: Edit nama takson secara in-place
void editTaxonNode(TaxonNode* root) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    cout << "\n--- Edit Nama Takson ---\n";
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    cin.ignore(10000, '\n');
    string targetNama, tingkatFilter, namaBaru;
    cout << "Masukkan nama takson yang ingin diubah: ";
    getline(cin, targetNama);
    targetNama = trimStr(targetNama);
    if (targetNama.empty()) {
        cout << "[!] Nama takson tidak boleh kosong.\n";
        return;
    }

    cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
    getline(cin, tingkatFilter);
    tingkatFilter = trimStr(tingkatFilter);

    TaxonNode* target = searchNodeByChoice(root, targetNama, tingkatFilter, metode);
    if (target == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        return;
    }

    cout << "Takson ditemukan: [" << target->tingkat << "] " << target->nama << "\n";
    cout << "Masukkan nama baru: ";
    getline(cin, namaBaru);
    namaBaru = trimStr(namaBaru);
    if (namaBaru.empty()) {
        cout << "[!] Nama baru tidak boleh kosong.\n";
        return;
    }

    // Cegah duplikasi nama pada saudara sejajar
    TaxonNode* duplicateCheck = (target->parent == nullptr)
        ? findRootSibling(root, namaBaru)
        : findDirectChild(target->parent, namaBaru);
    if (duplicateCheck != nullptr && duplicateCheck != target) {
        cout << "[!] Nama \"" << namaBaru << "\" sudah digunakan oleh takson saudara sejajar.\n";
        return;
    }

    string namaLama = target->nama;
    target->nama = namaBaru;
    cout << "[OK] Berhasil mengubah [" << target->tingkat << "] \"" << namaLama
         << "\" menjadi \"" << target->nama << "\".\n";
}

// Fitur 7B: Hapus simpul target beserta seluruh subtree (Cascade Delete Post-Order)
void deleteTaxonNodeMenu(TaxonNode*& root, int& totalNode) {
    if (root == nullptr) {
        cout << "[!] Pohon taksonomi masih kosong.\n";
        return;
    }

    cout << "\n--- Hapus Data Klasifikasi (Cascade Delete) ---\n";
    int metode = pilihAlgoritmaTraversal();
    if (metode != 1 && metode != 2) {
        cout << "[!] Pilihan algoritma tidak valid.\n";
        return;
    }

    cin.ignore(10000, '\n');
    string targetNama, tingkatFilter, konfirmasi;
    cout << "Masukkan nama takson yang ingin dihapus: ";
    getline(cin, targetNama);
    targetNama = trimStr(targetNama);
    if (targetNama.empty()) {
        cout << "[!] Nama takson tidak boleh kosong.\n";
        return;
    }

    cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
    getline(cin, tingkatFilter);
    tingkatFilter = trimStr(tingkatFilter);

    TaxonNode* target = searchNodeByChoice(root, targetNama, tingkatFilter, metode);
    if (target == nullptr) {
        cout << "[!] Takson \"" << targetNama << "\" tidak ditemukan.\n";
        return;
    }

    int akanDihapus = countSubtreeNodes(target, false);
    cout << "Takson ditemukan: [" << target->tingkat << "] " << target->nama << "\n";
    cout << "Peringatan: Menghapus simpul ini akan ikut menghapus " << akanDihapus
         << " simpul dalam subtree-nya.\n";
    cout << "Lanjutkan hapus? [y/n]: ";
    getline(cin, konfirmasi);
    if (toLowerStr(trimStr(konfirmasi)) != "y") {
        cout << "[INFO] Penghapusan dibatalkan.\n";
        return;
    }

    int terhapus = deleteSubtree(root, target);
    totalNode -= terhapus;
    cout << "[OK] Berhasil menghapus " << terhapus << " simpul secara Post-Order Cascade Delete. "
         << "Sisa simpul aktif: " << totalNode << "\n";
}

// Menu sub-pilihan Edit & Hapus Data Klasifikasi (Fitur 7)
void menuEditDanHapus(TaxonNode*& root, int& totalNode) {
    int sub = 0;
    cout << "\n=== MENU EDIT & HAPUS DATA ===\n";
    cout << "1. Edit Nama Takson\n";
    cout << "2. Hapus Takson & Subtree (Cascade Delete)\n";
    cout << "Pilih aksi [1-2]: ";
    if (!(cin >> sub)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input tidak valid.\n";
        return;
    }
    if (sub == 1) {
        editTaxonNode(root);
    } else if (sub == 2) {
        deleteTaxonNodeMenu(root, totalNode);
    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
}

// Menghapus seluruh pohon dari memori menggunakan deleteTree() dari tree_adt.h
void resetPohon(TaxonNode*& root, int& totalNode) {
    if (root == nullptr) {
        cout << "[INFO] Pohon sudah kosong.\n";
        return;
    }
    deleteTree(root);
    root = nullptr;
    totalNode = 0;
    cout << "[OK] Seluruh simpul pohon berhasil dihapus dari memori (deleteTree).\n";
}

// Helper rekursif untuk mengumpulkan jalur lengkap 7 tingkat untuk disimpan ke CSV
void collectFullPathsForCSV(TaxonNode* node, vector<string>& currentPath, vector<vector<string>>& rows) {
    TaxonNode* curr = node;
    while (curr != nullptr) {
        currentPath.push_back(curr->nama);
        if (currentPath.size() == 7) {
            rows.push_back(currentPath);
        } else if (curr->firstChild != nullptr) {
            collectFullPathsForCSV(curr->firstChild, currentPath, rows);
        }
        currentPath.pop_back();
        curr = curr->nextSibling;
    }
}

// Menyimpan seluruh jalur taksonomi lengkap (7 tingkat) ke file CSV
bool saveToCSV(TaxonNode* root, const string& filename, int& savedRows) {
    savedRows = 0;
    if (root == nullptr) {
        ofstream file(filename.c_str());
        if (!file.is_open()) return false;
        file.close();
        return true;
    }

    vector<string> currentPath;
    vector<vector<string>> rows;
    collectFullPathsForCSV(root, currentPath, rows);

    ofstream file(filename.c_str());
    if (!file.is_open()) {
        return false;
    }

    for (size_t i = 0; i < rows.size(); i++) {
        for (int j = 0; j < 7; j++) {
            file << "\"" << rows[i][j] << "\"";
            if (j < 6) file << ",";
        }
        file << "\n";
        savedRows++;
    }
    file.close();
    return true;
}

// Memuat data awal dari file CSV ke dalam General Tree (LCRS)
bool loadFromCSV(TaxonNode*& root, const string& filename, int& totalBaris, int& totalNode) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        return false;
    }

    string line;
    bool firstLine = true;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }

        stringstream ss(line);
        string cell;
        string cols[7];
        int idx = 0;

        while (getline(ss, cell, ',') && idx < 7) {
            cols[idx++] = stripQuotes(cell);
        }

        if (idx == 7) {
            if (firstLine && toLowerStr(cols[0]) == "kingdom") {
                firstLine = false;
                continue;
            }
            firstLine = false;
            insertTaxonPath(root, cols, totalNode);
            totalBaris++;
        }
    }
    file.close();
    return true;
}

// Menjalankan satu skenario benchmark DFS vs BFS pada akar pohon/sub-pohon tertentu
void runBenchmarkCase(const string& label,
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
         << setw(20) << "DFS (Call Stack)"
         << setw(20) << "BFS (TaxonQueue)" << "\n";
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
         << setw(20) << (to_string(dfsMaxDepth) + " frame (O(h))")
         << setw(20) << (to_string(bfsMaxQueue) + " node (O(w))") << "\n";
}

// Fitur 8: Benchmark perbandingan performa DFS vs BFS (sub-tree vs full tree)
void benchmarkDFSvsBFS(TaxonNode* root, int totalNode) {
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

// Menu sub-pilihan Simpan ke CSV / Reset Pohon
void menuPenyimpanan(TaxonNode*& root, int& totalNode, const string& csvFile) {
    int sub = 0;
    cout << "\n=== MENU PENYIMPANAN & RESET ===\n";
    cout << "1. Simpan Data Tree ke File CSV (" << csvFile << ")\n";
    cout << "2. Hapus / Reset Seluruh Pohon di Memori (deleteTree)\n";
    cout << "Pilih aksi [1-2]: ";
    if (!(cin >> sub)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input tidak valid.\n";
        return;
    }
    if (sub == 1) {
        int savedRows = 0;
        if (saveToCSV(root, csvFile, savedRows)) {
            cout << "[OK] Berhasil menyimpan " << savedRows << " jalur spesies lengkap ke " << csvFile << ".\n";
        } else {
            cout << "[!] Gagal membuka file " << csvFile << " untuk penulisan.\n";
        }
    } else if (sub == 2) {
        resetPohon(root, totalNode);
    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
}

int main() {
    TaxonNode* root = nullptr;
    const string CSV_FILE = "taxonomy.csv";
    int totalBaris = 0;
    int totalNode = 0;

    if (loadFromCSV(root, CSV_FILE, totalBaris, totalNode)) {
        cout << "[INFO] Berhasil memuat " << totalBaris << " baris data dari "
             << CSV_FILE << " (" << totalNode << " node dibuat).\n";
    } else {
        cout << "[!] File " << CSV_FILE << " tidak ditemukan.\n";
    }

    int pilihan = -1;

    do {
        cout << "\n======================================================\n";
        cout << "  SISTEM KLASIFIKASI TAKSONOMI BIOLOGI (LCRS TREE ADT)\n";
        cout << "  Total Simpul Aktif: " << totalNode << " node\n";
        cout << "======================================================\n";
        cout << "1. Visualisasi Tree Lengkap (DFS)\n";
        cout << "2. Visualisasi Hierarki per Level (BFS)\n";
        cout << "3. Tambah Data Klasifikasi (Insert Node / Jalur)\n";
        cout << "4. DFS Search (Penelusuran Mendalam dengan Trace)\n";
        cout << "5. BFS Search (Penelusuran per Level dengan Trace)\n";
        cout << "6. Pencarian Spesies & Jalur Klasifikasi (DFS / BFS)\n";
        cout << "7. Filter Taksonomi (Daftar Spesies di Bawah Kategori)\n";
        cout << "8. Edit & Hapus Data Klasifikasi (Cascade Delete)\n";
        cout << "9. Benchmark Performa DFS vs BFS\n";
        cout << "10. Simpan ke CSV / Reset Seluruh Pohon\n";
        cout << "0. Keluar Program\n";
        cout << "Pilih menu [0-10]: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Input harus berupa angka.\n";
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                displayTreeDFS(root);
                break;
            case 2:
                displayLevelBFS(root);
                break;
            case 3:
                menuTambahData(root, totalNode);
                break;
            case 4: {
                string target, tingkat;
                cin.ignore(10000, '\n');
                cout << "Masukkan nama takson yang dicari (DFS): ";
                getline(cin, target);
                cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
                getline(cin, tingkat);
                searchNodeWithTraceDFS(root, trimStr(target), trimStr(tingkat));
                break;
            }
            case 5: {
                string target, tingkat;
                cin.ignore(10000, '\n');
                cout << "Masukkan nama takson yang dicari (BFS): ";
                getline(cin, target);
                cout << "Filter tingkat takson (opsional, Enter jika bebas): ";
                getline(cin, tingkat);
                searchNodeWithTraceBFS(root, trimStr(target), trimStr(tingkat));
                break;
            }
            case 6: {
                int metode = pilihAlgoritmaTraversal();
                if (metode != 1 && metode != 2) {
                    cout << "[!] Pilihan algoritma tidak valid.\n";
                    break;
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
                break;
            }
            case 7: {
                int metode = pilihAlgoritmaTraversal();
                if (metode != 1 && metode != 2) {
                    cout << "[!] Pilihan algoritma tidak valid.\n";
                    break;
                }
                string kategori, tingkat;
                cin.ignore(10000, '\n');
                cout << "Masukkan nama kategori klasifikasi: ";
                getline(cin, kategori);
                cout << "Filter tingkat taksonomi (opsional, Enter jika bebas): ";
                getline(cin, tingkat);
                if (metode == 1) {
                    searchSpeciesDFS(root, trimStr(kategori), trimStr(tingkat));
                } else {
                    searchSpeciesBFS(root, trimStr(kategori), trimStr(tingkat));
                }
                break;
            }
            case 8:
                menuEditDanHapus(root, totalNode);
                break;
            case 9:
                benchmarkDFSvsBFS(root, totalNode);
                break;
            case 10:
                menuPenyimpanan(root, totalNode, CSV_FILE);
                break;
            case 0:
                deleteTree(root);
                root = nullptr;
                totalNode = 0;
                cout << "[INFO] Memori pohon dibersihkan (deleteTree). Program selesai.\n";
                break;
            default:
                cout << "[!] Pilihan menu tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
