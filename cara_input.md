# Panduan & Contoh Input Testing Program

Dokumen ini berisi contoh input berurutan untuk menguji seluruh fitur pada `./main.exe` dengan kondisi awal [taxonomy.csv](taxonomy.csv) saat ini (**15 baris data / 61 node aktif**, termasuk `Canis aureus`).

> **Tips:** Saat memasukkan nama `Mammalia`, perhatikan penulisannya menggunakan **2 huruf `m`** (`Mammalia`), bukan `Mamalia`.

---

## 1. Visualisasi Tree (Menu 1 & 2)

- **Visualisasi DFS:** masukkan `1`
  - *Hasil:* menampilkan seluruh hierarki pohon berindentasi dari `[Kingdom] Animalia` hingga `[Spesies]`.
- **Visualisasi BFS:** masukkan `2`
  - *Hasil:* menampilkan seluruh simpul per level (`[Level 0 - Kingdom]` s.d. `[Level 6 - Spesies]`).

---

## 2. Tambah Data Klasifikasi (Menu 3)

### Mode 1: Tambah 1 Node di Bawah Simpul Induk (`Insert Child`)
1. Pilih menu: `3`
2. Pilih mode: `1`
3. Pilih algoritma: `1` (DFS)
4. Nama simpul induk: `Canis`
5. Filter tingkat simpul induk: *(tekan Enter)*
6. Tingkat takson simpul baru: *(tekan Enter untuk otomatis `Spesies`)*
7. Nama Spesies baru: `Canis latrans`

- *Hasil:* `[OK] Simpul [Spesies] Canis latrans berhasil ditambahkan di bawah [Genus] Canis. Total simpul: 62`.
- *(Opsional uji validasi duplikat: ulangi langkah di atas dengan nama `Canis latrans` -> ditolak dengan pesan `[!] Data duplikat`.)*

### Mode 2: Tambah Jalur Taksonomi Lengkap (7 Tingkat)
1. Pilih menu: `3`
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

## 3. DFS Search & BFS Search dengan Trace (Menu 4 & 5)

### DFS Search (Menu 4)
1. Pilih menu: `4`
2. Nama takson yang dicari: `Panthera leo`
3. Filter tingkat takson: *(tekan Enter)*

- *Hasil:* menampilkan jejak kunjungan mendalam (`[DFS Kedalaman ...]`) hingga menemukan `[Spesies] Panthera leo` beserta statistik node dikunjungi, kedalaman tumpukan maks (`7`), dan jalur klasifikasi lengkap.

### BFS Search (Menu 5)
1. Pilih menu: `5`
2. Nama takson yang dicari: `Panthera leo`
3. Filter tingkat takson: *(tekan Enter)*

- *Hasil:* menampilkan jejak kunjungan per level (`[BFS Level 0]` s.d. `[BFS Level 6]`) hingga menemukan `[Spesies] Panthera leo` beserta statistik node dikunjungi dan ukuran antrean maks.

---

## 4. Pencarian Spesies & Jalur Klasifikasi (Menu 6)

### Kasus Normal
1. Pilih menu: `6`
2. Pilih algoritma: `2` (BFS)
3. Nama spesies yang dicari: `Vombatus Ursinus`

- *Hasil:* menampilkan jalur lengkap `Animalia -> Chordata -> Mammalia -> Diprotodontia -> Vombatidae -> Vombatus -> Vombatus Ursinus`.

### Kasus Nama Kembar (`Ordo` vs `Spesies`)
1. Pilih menu: `6`
2. Pilih algoritma: `1` (DFS)
3. Nama spesies yang dicari: `Coelacanthiformes`

- *Hasil:* tepat menemukan `[Spesies] Coelacanthiformes` di bawah Genus `Latimeria`, bukan berhenti di `[Ordo] Coelacanthiformes`.

---

## 5. Filter Taksonomi (Menu 7)

### Filter Ordo `Carnivora`
1. Pilih menu: `7`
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
1. Pilih menu: `7`
2. Pilih algoritma: `1` (DFS)
3. Nama kategori klasifikasi: `Coelacanthiformes`
4. Filter tingkat taksonomi: `Ordo`

- *Hasil:* menampilkan `1. Coelacanthiformes (Genus: Latimeria)`.

---

## 6. Edit & Hapus Data / Cascade Delete (Menu 8)

### Edit Nama Takson
1. Pilih menu: `8`
2. Pilih aksi: `1`
3. Pilih algoritma: `2` (BFS)
4. Nama takson yang ingin diubah: `Canis latrans`
5. Filter tingkat takson: *(tekan Enter)*
6. Nama baru: `Canis mesomelas`

- *Hasil:* `[OK] Berhasil mengubah [Spesies] "Canis latrans" menjadi "Canis mesomelas"`.

### Hapus Subtree (Cascade Delete Post-Order)
1. Pilih menu: `8`
2. Pilih aksi: `2`
3. Pilih algoritma: `1` (DFS)
4. Nama takson yang ingin dihapus: `Felidae`
5. Filter tingkat takson: *(tekan Enter)*
6. Lanjutkan hapus?: `y`

- *Hasil:* menghapus `3 simpul` (`Felidae`, `Panthera`, `Panthera leo`) -> `Sisa simpul aktif: 62`.
- *(Verifikasi dengan Menu `1`: `Canidae` dan `Mustelidae` tetap utuh.)*

---

## 7. Benchmark Performa DFS vs BFS (Menu 9)

1. Pilih menu: `9`
2. Nama takson/spesies target: `Vombatus Ursinus` *(perhatikan ejaan `Vombatus`, tanpa huruf `r`)*
3. Nama kategori sub-tree: `Mammalia` *(atau tekan Enter untuk menguji pohon penuh saja)*

- *Hasil:* menampilkan tabel perbandingan `Status` (`Ditemukan`), `Node Dikunjungi`, `Rata-rata Waktu (us)`, dan `Memori Tambahan Maks` (`O(h)` frame vs `O(w)` node) pada sub-tree `Mammalia` dan pohon penuh.

---

## 8. Simpan ke CSV / Reset & Keluar (Menu 10 & 0)

- **Simpan ke CSV (opsional — akan menimpa `taxonomy.csv` dengan kondisi pohon saat ini):** pilih `10` -> `1`.
- **Reset pohon di memori (opsional):** pilih `10` -> `2`.
- **Keluar program:** pilih `0` -> membersihkan memori dengan `deleteTree`.
