# Panduan & Contoh Input Testing Program

Dokumen ini berisi contoh input berurutan untuk menguji seluruh fitur pada `./main.exe` dengan data awal yang sudah di-hardcode di [seed_data.h](seed_data.h) (**15 jalur data / 61 node aktif**, termasuk `Canis aureus`).

> **Tips:** Saat memasukkan nama `Mammalia`, perhatikan penulisannya menggunakan **2 huruf `m`** (`Mammalia`), bukan `Mamalia`.

---

## 1. Visualisasi Tree (Menu 1)

- **Visualisasi DFS (berindentasi):** pilih menu `1` -> pilih algoritma `1` (DFS).
- **Visualisasi BFS (per level):** pilih menu `1` -> pilih algoritma `2` (BFS).

---

## 2. Tambah Data Klasifikasi (Menu 2)

### Mode 1: Tambah 1 Node di Bawah Simpul Induk (`Insert Child`)
1. Pilih menu: `2`
2. Pilih mode: `1`
3. Pilih algoritma: `1` (DFS)
4. Nama simpul induk: `Canis`
5. Filter tingkat simpul induk: *(tekan Enter)*
6. Tingkat takson simpul baru: *(tekan Enter untuk otomatis `Spesies`)*
7. Nama Spesies baru: `Canis latrans`

- *Hasil:* `[OK] Simpul [Spesies] Canis latrans berhasil ditambahkan di bawah [Genus] Canis. Total simpul: 62`.
- *(Opsional uji validasi duplikat: ulangi langkah di atas dengan nama `Canis latrans` -> ditolak dengan pesan `[!] Data duplikat`.)*

### Mode 2: Tambah Jalur Taksonomi Lengkap (7 Tingkat)
1. Pilih menu: `2`
2. Pilih mode: `2`
3. Masukkan Kingdom: `Animalia`
4. Masukkan Filum: `Chordata`
5. Masukkan Kelas: `Mammalia` *(pastikan 2 huruf `m`)*
6. Masukkan Ordo: `Carnivora`
7. Masukkan Famili: `Felidae`
8. Masukkan Genus: `Panthera`
9. Masukkan Spesies: `Panthera leo`

- *Hasil:* 3 node baru (`Felidae`, `Panthera`, `Panthera leo`) ditambahkan -> `Total simpul saat ini: 65 node`.

---

## 3. DFS Search & BFS Search dengan Trace (Menu 3 & 4)

### DFS Search (Menu 3)
1. Pilih menu: `3`
2. Nama takson yang dicari: `Panthera leo`
3. Filter tingkat takson: *(tekan Enter)*

- *Hasil:* menampilkan jejak kunjungan mendalam (`[DFS Kedalaman ...]`) hingga menemukan `[Spesies] Panthera leo` beserta statistik node dikunjungi, ukuran stack maks (`4`), dan jalur klasifikasi lengkap.

### BFS Search (Menu 4)
1. Pilih menu: `4`
2. Nama takson yang dicari: `Panthera leo`
3. Filter tingkat takson: *(tekan Enter)*

- *Hasil:* menampilkan jejak kunjungan per level (`[BFS Level 0]` s.d. `[BFS Level 6]`) hingga menemukan `[Spesies] Panthera leo` beserta statistik node dikunjungi dan ukuran antrean maks.

---

## 4. Pencarian Spesies & Jalur Klasifikasi (Menu 5)

### Kasus Normal
1. Pilih menu: `5`
2. Pilih algoritma: `2` (BFS)
3. Nama spesies yang dicari: `Vombatus Ursinus`

- *Hasil:* menampilkan jalur lengkap `Animalia -> Chordata -> Mammalia -> Diprotodontia -> Vombatidae -> Vombatus -> Vombatus Ursinus`.

### Kasus Nama Kembar (`Ordo` vs `Spesies`)
1. Pilih menu: `5`
2. Pilih algoritma: `1` (DFS)
3. Nama spesies yang dicari: `Coelacanthiformes`

- *Hasil:* tepat menemukan `[Spesies] Coelacanthiformes` di bawah Genus `Latimeria`, bukan berhenti di `[Ordo] Coelacanthiformes`.

---

## 5. Filter Taksonomi (Menu 6)

### Filter Ordo `Carnivora`
1. Pilih menu: `6`
2. Pilih algoritma: `2` (BFS)
3. Nama kategori klasifikasi: `Carnivora`
4. Filter tingkat taksonomi: *(tekan Enter)*

- *Hasil:* menampilkan **5 spesies** di bawah `Carnivora`:
  1. `Canis lupus`
  2. `Canis aureus`
  3. `Canis latrans`
  4. `Lutra Canadensis`
  5. `Panthera leo`

### Filter Nama Kembar dengan Tingkat Spesifik
1. Pilih menu: `6`
2. Pilih algoritma: `1` (DFS)
3. Nama kategori klasifikasi: `Coelacanthiformes`
4. Filter tingkat taksonomi: `Ordo`

- *Hasil:* menampilkan `1. Coelacanthiformes (Genus: Latimeria)`.

---

## 6. Edit & Hapus Data / Cascade Delete (Menu 7)

### Edit Nama Takson
1. Pilih menu: `7`
2. Pilih aksi: `1`
3. Pilih algoritma: `2` (BFS)
4. Nama takson yang ingin diubah: `Canis latrans`
5. Filter tingkat takson: *(tekan Enter)*
6. Nama baru: `Canis mesomelas`

- *Hasil:* `[OK] Berhasil mengubah [Spesies] "Canis latrans" menjadi "Canis mesomelas"`.

### Hapus Subtree (Cascade Delete Post-Order)
1. Pilih menu: `7`
2. Pilih aksi: `2`
3. Pilih algoritma: `1` (DFS)
4. Nama takson yang ingin dihapus: `Felidae`
5. Filter tingkat takson: *(tekan Enter)*
6. Lanjutkan hapus?: `y`

- *Hasil:* menghapus `3 simpul` (`Felidae`, `Panthera`, `Panthera leo`) -> `Sisa simpul aktif: 62`.
- *(Verifikasi dengan Menu `1` -> `1`: `Canidae` dan `Mustelidae` tetap utuh.)*

---

## 7. Benchmark Performa DFS vs BFS (Menu 8)

1. Pilih menu: `8`
2. Nama takson/spesies target: `Vombatus Ursinus` *(perhatikan ejaan `Vombatus`, tanpa huruf `r`)*
3. Nama kategori sub-tree: `Mammalia` *(atau tekan Enter untuk menguji pohon penuh saja)*

- *Hasil:* menampilkan tabel perbandingan `Status` (`Ditemukan`), `Node Dikunjungi`, `Rata-rata Waktu (us)`, dan `Memori Tambahan Maks` (`O(h)` node vs `O(w)` node) pada sub-tree `Mammalia` dan pohon penuh.

---

## 8. Reset Pohon & Keluar (Menu 9 & 0)

- **Reset seluruh pohon di memori (`deleteTree`):** pilih `9`.
- **Keluar program:** pilih `0` -> membersihkan memori dengan `deleteTree`.
