#include "tree_adt.h"
#include "cli_menu.h"
#include "seed_data.h"
#include "1_visualisasi.h"
#include "2_insert_taxon.h"
#include "3_dfs_view.h"
#include "4_bfs_queue.h"
#include "5_species_search.h"
#include "6_taxonomy_filter.h"
#include "7_edit_delete.h"
#include "8_benchmark.h"


using namespace std;

int main() {
  TaxonNode *root = nullptr;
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
