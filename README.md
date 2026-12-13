# Simulasi Feeding Frenzy

# Daftar Anggota Kelompok
1. Aqil Mujahid Solahuddin / 103052500005
2. Ningtyas Ayudya Larasati / 103052500058
3. Alyssa Nisrina Fiska / 103052500071
Kelas : DS-49-03

program mengimplementasikan dua jenis struktur data, yaitu:
1. **Doubly Linked List (`dll.h` & `dll.cpp`) — Struktur Data Linier:**
   Digunakan untuk mengelola daftar seluruh ikan aktif di dalam arena secara dinamis.
   Setiap *node* menyimpan informasi `id`, koordinat posisi (`x`, `y`), `bobot`, dan `simbol` ikan.
   Struktur ini memudahkan proses penelusuran posisi tiap giliran, menghapus ikan NPC (*deleteNode*) saat dimakan pemain, serta penambahan ikan NPC baru (*insertLast*).
2. **Binary Search Tree (`tree.h` & `tree.cpp`) — Struktur Data Nonlinier:**
   Digunakan untuk merepresentasikan hierarki tingkatan ukuran ikan (*tier/evolution tree*) berdasarkan batas bobotnya (`<= 6` Kecil `'o'`, `<= 10` Sedang `'O'`, dan `> 10` Besar `'H'`),
   sekaligus menangani logika klasifikasi simbol dan validasi mekanik makan/dimakan (`bisaDimakan`).

# Fitur-fitur Utama
- Arena Simulasi Berbasis Teks: Menampilkan peta arena laut berukuran 30 x 13 lengkap dengan batas dinding, posisi pemain (@), serta sebaran ikan liar dengan simbol berbeda sesuai ukurannya.
- Pergerakan Interaktif & AI Ikan Liar: Pemain dapat bergerak ke empat arah (w, a, s, d), sementara seluruh ikan di dalam Doubly Linked List bergerak secara acak setiap giliran tanpa saling bertumpuk.
- Mekanik Makan & Pertumbuhan Bobot: Jika pemain menyentuh ikan dengan bobot $\le$ bobot pemain, ikan tersebut akan dimakan, dihapus dari Doubly Linked List, dan bobot pemain akan bertambah.
- Jika pemain menyentuh ikan dengan bobot $>$ bobot pemain, permainan berakhir (Game Over).
- Respawn System: Setiap kali ada ikan yang berhasil dimakan, sistem akan otomatis memunculkan ikan baru pada koordinat kosong secara acak dengan bobot dan simbol yang diklasifikasikan melalui Binary Search Tree.
- Panel Status & Legenda: Menampilkan koordinat pemain terkini, total bobot saat ini, legenda ukuran ikan, serta pesan informasi kejadian (berhasil makan, mentok dinding, atau game over).

# Instalasi dan Penggunaan

# Langkah-langkah instalasi
1. Buka halaman utama repository GitHub ini.
2. Klik tombol hijau <> Code di bagian atas daftar file lalu pilih Download ZIP.
3. Ekstrak (Extract All) file .zip yang sudah terunduh ke dalam satu folder.
4. Buka terminal/CMD di dalam folder hasil ekstrak tersebut (atau buka lewat Code::Blocks/VS Code), lalu langsung kompilasi dan jalankan programnya
   'g++ main.cpp dll.cpp tree.cpp -o feeding_frenzy'

# Kontrol Permainan
Saat arena simulasi muncul di layar terminal, masukkan salah satu karakter perintah berikut lalu tekan Enter:
# Tombol Fungsi
w : Menggerakkan ikan pemain ke Atas
s : Menggerakkan ikan pemain ke Bawah
a : Menggerakkan ikan pemain ke Kiri
d : Menggerakkan ikan pemain ke Kanan
q : Keluar dari permainan

# Legenda Simbol di Arena
@ : Karakter Pemain (bobot awal 6)
o : Ikan Kecil (Bobot <= 6)
O : Ikan Sedang (Bobot <= 10)
H : Ikan Besar (Bobot > 10)
