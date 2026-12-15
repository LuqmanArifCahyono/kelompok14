#include "tree_adt.h"
#include "visualisasi.h"
#include "dfs_view.h"
#include "bfs_queue.h"
#include "insert_taxon.h"
#include "species_search.h"
#include "taxonomy_filter.h"
#include "edit_delete.h"
#include "benchmark.h"
#include "seed_data.h"
#include "cli_menu.h"

using namespace std;

int main() {
    TaxonNode* root = nullptr;
    int totalNode = 0;

    initDataDefault(root, totalNode);

    int pilihan = -1;
    do {
        tampilkanMenuUtama(totalNode);
        pilihan = bacaPilihanMenu();

        switch (pilihan) {
            case 1:
                menuVisualisasiTree(root);
                break;
            case 2:
                menuTambahData(root, totalNode);
                break;
            case 3:
                menuSearchDFS(root);
                break;
            case 4:
                menuSearchBFS(root);
                break;
            case 5:
                menuPencarianSpesies(root);
                break;
            case 6:
                menuFilterTaksonomi(root);
                break;
            case 7:
                menuEditDanHapus(root, totalNode);
                break;
            case 8:
                benchmarkDFSvsBFS(root, totalNode);
                break;
            case 9:
                resetPohon(root, totalNode);
                break;
            case 0:
                bersihkanSaatKeluar(root, totalNode);
                break;
            case -1:
                break;
            default:
                cout << "[!] Pilihan menu tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
