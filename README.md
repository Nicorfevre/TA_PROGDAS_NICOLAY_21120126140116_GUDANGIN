# Gudangin – Pemantau Stok Gudang (FIFO)

**Tugas Akhir Praktikum Pemrograman Dasar (TA-Progdas)**

Gudangin adalah aplikasi desktop Windows untuk mencatat stok barang gudang per *batch*,
mengeluarkan barang dengan metode **FIFO** (*First In, First Out*), dan memberi
**peringatan** untuk barang yang sudah kedaluwarsa, hampir kedaluwarsa, atau stoknya menipis.

Aplikasi dibuat dengan **C++/CLI (Windows Forms, .NET Framework 4.8)**. Logika inti
ditulis dalam C++ murni (`Stok.h`) dan dipisah dari tampilan GUI (`MyForm.h`).

---

## Fitur

- **Barang masuk (enqueue)** – menambah batch barang baru dengan jenis, nama, jumlah, dan tanggal kedaluwarsa (ED).
- **Barang keluar (dequeue FIFO)** – mengeluarkan barang mulai dari batch yang paling lama masuk. Jika satu batch tidak cukup, sisanya diambil dari batch berikutnya.
- **Dua jenis barang** dengan batas peringatan berbeda:
  - *Pangan* → peringatan "HAMPIR ED" bila sisa ≤ 7 hari
  - *Obat* → peringatan "HAMPIR ED" bila sisa ≤ 30 hari
- **Status otomatis** tiap batch: `Aman`, `HAMPIR ED` (kuning), `KEDALUWARSA` (merah).
- **Cek peringatan** – menampilkan daftar barang kedaluwarsa, hampir ED, dan stok layak pakai yang di bawah batas minimum.
- **Mode simulasi tanggal** – mengganti "hari ini" dengan tanggal pilihan untuk menguji peringatan tanpa mengubah jam komputer.
- **Isi data contoh** – mengisi 5 batch contoh (Paracetamol, Susu UHT, Roti) yang tanggalnya relatif terhadap hari ini.
- **Log aktivitas** – setiap aksi tercatat beserta jamnya.
- **Layar penuh** – tekan `F11` untuk masuk/keluar layar penuh, `Esc` untuk keluar.

---

## Penerapan Materi Praktikum

| Modul | Materi | Penerapan di Gudangin |
|-------|--------|------------------------|
| 1 | Tipe data & array | `struct Tanggal`, array pointer `Barang**` sebagai penyimpan antrean |
| 2 | Pengkondisian | Penentuan status (Aman / HAMPIR ED / KEDALUWARSA), validasi input, cek antrean penuh |
| 3 | Perulangan | Loop FIFO pada `keluar()`, loop pengecekan peringatan dan daftar stok |
| 4 | Function / method | `keHari()`, `sisaHari()`, `masuk()`, `keluar()`, `daftar()`, `peringatan()` |
| 5 | Class, constructor, inheritance | `Barang` → `BarangPangan` dan `Obat`; constructor/destructor `QueueStok` dan `GudangStok` |
| 6 | Encapsulation, getter/setter, abstract, polymorphism | Atribut `private` + getter/setter; `Barang` abstract dengan method virtual murni `batasPeringatan()` dan `jenis()` |
| 7 | Queue | `QueueStok` berupa *circular queue* (front, rear, kapasitas 20 batch per nama barang) |
| 8 | GUI | Windows Forms dengan C++/CLI (`MyForm.h`) |

---

## Struktur Program

```
Gudangin/
├── Gudangin.slnx              # Solution Visual Studio
├── README.md
├── .gitignore
└── Gudangin/
    ├── Gudangin.vcxproj       # Project C++/CLI (.NET Framework 4.8)
    ├── MyForm.cpp             # Entry point main()
    ├── MyForm.h               # Tampilan GUI dan event handler
    └── Stok.h                 # Logika inti (C++ murni)
```

### Kelas utama (`Stok.h`)

```
Tanggal            struct tanggal sederhana + konversi ke jumlah hari
Barang (abstract)  nama, jumlah, tglED; batasPeringatan(), jenis()
 ├─ BarangPangan   batas peringatan 7 hari
 └─ Obat           batas peringatan 30 hari
QueueStok          circular queue berisi Barang* (maks 20 batch)
GudangStok         std::map<nama, QueueStok*>; satu antrean FIFO per nama barang
```

### Alur FIFO barang keluar

1. Cari antrean berdasarkan nama barang.
2. Selama jumlah yang diminta masih ada **dan** antrean tidak kosong:
   - Ambil batch terdepan (paling lama).
   - Jika stok batch ≤ sisa permintaan → batch habis, `dequeue`.
   - Jika stok batch > sisa permintaan → kurangi jumlah batch, selesai.
3. Jika antrean menjadi kosong, antrean dihapus.
4. Jika stok tidak cukup, ditampilkan berapa yang terpenuhi dan berapa yang kurang.

---

## Langkah Pengerjaan

### 1. Menyiapkan Visual Studio

1. Buka **Visual Studio Installer**, lalu klik **Modify** pada Visual Studio yang terpasang.
2. Pada tab **Workloads**, centang **Desktop development with C++**.
3. Pindah ke tab **Individual components**, cari dan centang:
   - **C++/CLI support for v145 build tools (Latest)**
   - **.NET Framework 4.8 targeting pack**
4. Klik **Modify** dan tunggu sampai instalasi selesai.

### 2. Membuat project baru

1. Buka Visual Studio, pilih **Create a new project**.
2. Pada kolom pencarian ketik `CLR`, lalu pilih **CLR Empty Project (.NET Framework)**, klik **Next**.
3. Isi:
   - **Project name**: `Gudangin`
   - **Location**: folder tempat menyimpan project (misalnya `C:\ProDas`)
   - **Framework**: `.NET Framework 4.8`
4. Klik **Create**.

### 3. Menambahkan file program

1. Pada **Solution Explorer**, klik kanan folder **Header Files** → **Add** → **New Item...**
   → pilih **Header File (.h)** → beri nama `Stok.h` → **Add**.
   Isi file ini dengan logika inti: `struct Tanggal`, class `Barang`, `BarangPangan`, `Obat`,
   `QueueStok`, dan `GudangStok`.
2. Ulangi langkah yang sama untuk membuat `MyForm.h`.
   Isi dengan class `MyForm` (turunan `Form`) yang membuat semua kontrol GUI lewat kode dan
   memanggil fungsi-fungsi dari `Stok.h`.
3. Klik kanan folder **Source Files** → **Add** → **New Item...** → pilih **C++ File (.cpp)**
   → beri nama `MyForm.cpp` → **Add**. Isi dengan fungsi `main()`:

   ```cpp
   #include "MyForm.h"

   using namespace System;
   using namespace System::Windows::Forms;

   [STAThread]
   int main(array<String^>^ args)
   {
       Application::EnableVisualStyles();
       Application::SetCompatibleTextRenderingDefault(false);

       GudanginKelxx::MyForm form;
       Application::Run(% form);
       return 0;
   }
   ```

> Referensi `System.dll`, `System.Drawing.dll`, dan `System.Windows.Forms.dll` sudah ditulis
> dengan `#using` di bagian atas `MyForm.h`, jadi **tidak perlu Add Reference manual**.

### 4. Mengatur properti project

Supaya program langsung tampil sebagai jendela (tanpa jendela console hitam):

1. Klik kanan project **Gudangin** → **Properties**.
2. Di bagian atas, ubah **Configuration** menjadi `All Configurations` dan **Platform** menjadi `All Platforms`.
3. Buka **Configuration Properties** → **Advanced**, pastikan:
   - **Common Language Runtime Support** = `.NET Framework Runtime Support (/clr)`
   - **Character Set** = `Use Unicode Character Set`
4. Buka **Linker** → **System**, ubah **SubSystem** menjadi `Windows (/SUBSYSTEM:WINDOWS)`.
5. Buka **Linker** → **Advanced**, isi **Entry Point** dengan `main`.
6. Klik **Apply** → **OK**.

### 5. Build dan menjalankan program

1. Pada toolbar atas, pilih konfigurasi **Debug** dan platform **x64**.
2. Klik menu **Build** → **Build Solution** (`Ctrl + Shift + B`).
3. Cek jendela **Output**, pastikan muncul `Build: 1 succeeded, 0 failed`.
   Jika ada error, lihat jendela **Error List** dan perbaiki kodenya.
4. Jalankan dengan **Debug** → **Start Without Debugging** (`Ctrl + F5`).
5. Program akan terbuka dalam keadaan maximized. File `.exe` hasil build ada di
   `x64\Debug\Gudangin.exe`.

### 6. Membuka project yang sudah ada

Jika project sudah tersedia (misalnya hasil clone dari repository):

1. Buka Visual Studio → **Open a project or solution**.
2. Pilih file `Gudangin.slnx`.
3. Lanjutkan dari langkah **5. Build dan menjalankan program**.

> **Catatan:** `MyForm.h` dibuat sepenuhnya lewat kode, jadi **jangan dibuka dengan Designer**
> (double-click bisa membuka Designer dan memunculkan error). Klik kanan `MyForm.h` → **View Code** (`F7`).

---

## Batasan

- Data disimpan di memori saja; stok hilang saat aplikasi ditutup.
- Maksimal 20 batch per nama barang (antrean penuh → batch baru ditolak).
- Barang dengan nama yang sama dianggap satu antrean walaupun jenisnya berbeda.
