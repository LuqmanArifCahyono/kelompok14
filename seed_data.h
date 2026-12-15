#ifndef SEED_DATA_H
#define SEED_DATA_H

#include <iostream>
#include <string>
#include "tree_adt.h"
#include "2_insert_taxon.h"

// Memuat data awal taksonomi (hardcode) ke dalam General Tree (LCRS)
inline void initDataDefault(TaxonNode*& root, int& totalNode) {
    const int JUMLAH_DATA = 15;
    const string DATA_AWAL[JUMLAH_DATA][7] = {
        {"Animalia", "Chordata", "Mammalia", "Tubulidentata", "Orycteropodidae", "Orycteropus", "Orycteropus afer"},
        {"Animalia", "Chordata", "Mammalia", "Artiodactyla", "Bovidae", "Addax", "Addax nasomaculatus"},
        {"Animalia", "Chordata", "Mammalia", "Carnivora", "Canidae", "Canis", "Canis lupus"},
        {"Animalia", "Chordata", "Mammalia", "Carnivora", "Canidae", "Canis", "Canis aureus"},
        {"Animalia", "Chordata", "Mammalia", "Carnivora", "Mustelidae", "Lutra", "Lutra Canadensis"},
        {"Animalia", "Chordata", "Mammalia", "Lagomorpha", "Ochotonidae", "Ochotona", "Ochotona Minor"},
        {"Animalia", "Chordata", "Mammalia", "Rodentia", "Sciuridae", "Tamiasciurus", "Tamiasciurus hudsonicus"},
        {"Animalia", "Chordata", "Mammalia", "Diprotodontia", "Vombatidae", "Vombatus", "Vombatus Ursinus"},
        {"Animalia", "Chordata", "Aves", "Sphenisciformes", "Spheniscidae", "Pygoscelis", "Pygoscelis adeliae"},
        {"Animalia", "Chordata", "Aves", "Sphenisciformes", "Spheniscidae", "Spheniscus", "Spheniscus Mendiculus"},
        {"Animalia", "Chordata", "Aves", "Strigiformes", "Tytonidae", "Tyto", "Tyto alba"},
        {"Animalia", "Chordata", "Aves", "Passeriforme", "Cardinalidae", "Passerina", "Passerina caerulea"},
        {"Animalia", "Chordata", "Actinopterygii", "Scorpaeniformes", "Psychrolutidae", "Psychrolutes", "Psychrolutes marcidus"},
        {"Animalia", "Chordata", "Sarcopterygii", "Coelacanthiformes", "Latimeriidae", "Latimeria", "Coelacanthiformes"},
        {"Animalia", "Chordata", "Chondrichthyes", "Lamniformes", "Lamnidae", "Carcharodon", "Carcharodon carcharias"}
    };

    for (int i = 0; i < JUMLAH_DATA; i++) {
        insertTaxonPath(root, DATA_AWAL[i], totalNode);
    }

    cout << "[INFO] Berhasil memuat " << JUMLAH_DATA
         << " data awal taksonomi (" << totalNode << " node dibuat).\n";
}

// Menghapus seluruh pohon dari memori menggunakan deleteTree() dari tree_adt.h
inline void resetPohon(TaxonNode*& root, int& totalNode) {
    if (root == nullptr) {
        cout << "[INFO] Pohon sudah kosong.\n";
        return;
    }
    deleteTree(root);
    root = nullptr;
    totalNode = 0;
    cout << "[OK] Seluruh simpul pohon berhasil dihapus dari memori (deleteTree).\n";
}

// Pembersihan memori saat keluar program (Menu 0)
inline void bersihkanSaatKeluar(TaxonNode*& root, int& totalNode) {
    deleteTree(root);
    root = nullptr;
    totalNode = 0;
    cout << "[INFO] Memori pohon dibersihkan (deleteTree). Program selesai.\n";
}

#endif
