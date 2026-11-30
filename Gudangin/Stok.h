#pragma once
// ============================================================
//  Gudangin - logika inti (C++ murni, tanpa GUI)
//  Modul 1 : tipe data, array (penyimpan antrean)
//  Modul 2 : pengkondisian (status barang, validasi)
//  Modul 3 : perulangan (FIFO keluar, cek peringatan)
//  Modul 4 : function / method
//  Modul 5 : class, constructor, inheritance
//  Modul 6 : encapsulation, getter/setter, abstract, polymorphism
//  Modul 7 : Queue (circular queue)
// ============================================================
#include <string>
#include <vector>
#include <map>

// ---------- Tanggal sederhana (tanpa <ctime>) ----------
struct Tanggal {
    int hari, bulan, tahun;

    Tanggal(int h = 1, int b = 1, int t = 1970) : hari(h), bulan(b), tahun(t) {}

    // Jumlah hari sejak 01/01/1970, dipakai untuk menghitung selisih hari
    long keHari() const {
        int y = tahun - (bulan <= 2 ? 1 : 0);
        long era = (y >= 0 ? y : y - 399) / 400;
        long yoe = y - era * 400;
        long mp = (bulan > 2) ? (bulan - 3) : (bulan + 9);
        long doy = (153 * mp + 2) / 5 + hari - 1;
        long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe - 719468;
    }

    static std::string dua(int n) {
        return std::string(n < 10 ? "0" : "") + std::to_string(n);
    }

    std::string teks() const {
        return dua(hari) + "/" + dua(bulan) + "/" + std::to_string(tahun);
    }
};

// ---------- Barang (abstract class) ----------
class Barang {
private:                       // Encapsulation: atribut tidak bisa diakses langsung
    std::string nama;
    int jumlah;
    Tanggal tglED;

public:
    Barang(const std::string& n, int j, const Tanggal& t)
        : nama(n), jumlah(j), tglED(t) {
    }
    virtual ~Barang() {}

    // Getter
    std::string getNama() const { return nama; }
    int getJumlah() const { return jumlah; }
    Tanggal getTglED() const { return tglED; }

    // Setter
    void setJumlah(int j) { jumlah = (j < 0) ? 0 : j; }

    // Sisa hari sampai kedaluwarsa (negatif = sudah lewat)
    int sisaHari(const Tanggal& hariIni) const {
        return (int)(tglED.keHari() - hariIni.keHari());
    }

    // Abstract method: wajib di-override (polymorphism)
    virtual int batasPeringatan() const = 0;
    virtual std::string jenis() const = 0;
};

class BarangPangan : public Barang {
public:
    BarangPangan(const std::string& n, int j, const Tanggal& t) : Barang(n, j, t) {}
    int batasPeringatan() const override { return 7; }       // pangan: 7 hari
    std::string jenis() const override { return "Pangan"; }
};

class Obat : public Barang {
public:
    Obat(const std::string& n, int j, const Tanggal& t) : Barang(n, j, t) {}
    int batasPeringatan() const override { return 30; }      // obat: 30 hari
    std::string jenis() const override { return "Obat"; }
};

// ---------- Circular Queue untuk batch barang ----------
class QueueStok {
private:
    Barang** data;         // array penyimpan pointer batch
    int kapasitas;
    int depan;             // indeks front
    int belakang;          // indeks rear
    int banyak;            // jumlah batch di antrean

public:
    explicit QueueStok(int kap = 20)
        : data(new Barang* [kap]), kapasitas(kap), depan(0), belakang(kap - 1), banyak(0) {
        for (int i = 0; i < kapasitas; i++) data[i] = nullptr;
    }
    ~QueueStok() {
        while (!kosong()) dequeue();
        delete[] data;
    }
    QueueStok(const QueueStok&) = delete;
    QueueStok& operator=(const QueueStok&) = delete;

    bool kosong() const { return banyak == 0; }
    bool penuh() const { return banyak == kapasitas; }
    int ukuran() const { return banyak; }
    int getKapasitas() const { return kapasitas; }

    // Enqueue: tambah ke belakang. Antrean menjadi pemilik pointer.
    bool enqueue(Barang* b) {
        if (penuh()) return false;
        belakang = (belakang + 1) % kapasitas;
        data[belakang] = b;
        banyak++;
        return true;
    }

    // Dequeue: buang batch paling depan
    void dequeue() {
        if (kosong()) return;
        delete data[depan];
        data[depan] = nullptr;
        depan = (depan + 1) % kapasitas;
        banyak--;
    }

    Barang* terdepan() const { return kosong() ? nullptr : data[depan]; }

    // Batch ke-i dihitung dari depan (0 = paling lama)
    Barang* ambil(int i) const {
        if (i < 0 || i >= banyak) return nullptr;
        return data[(depan + i) % kapasitas];
    }
};

// ---------- Satu baris data stok untuk ditampilkan ----------
struct BarisStok {
    std::string jenis;
    std::string nama;
    int jumlah;
    Tanggal ed;
    int sisaHari;
    std::string status;    // "Aman", "HAMPIR ED", "KEDALUWARSA"
};

// ---------- Gudang: satu antrean FIFO per nama barang ----------
class GudangStok {
private:
    std::map<std::string, QueueStok*> antrean;
    int kapasitasPerBarang;

public:
    explicit GudangStok(int kap = 20) : kapasitasPerBarang(kap) {}
    ~GudangStok() {
        for (std::map<std::string, QueueStok*>::iterator it = antrean.begin();
            it != antrean.end(); ++it)
            delete it->second;
    }
    GudangStok(const GudangStok&) = delete;
    GudangStok& operator=(const GudangStok&) = delete;

    // Barang masuk (enqueue). Gudang menjadi pemilik pointer b.
    bool masuk(Barang* b, std::string& pesan) {
        std::string nama = b->getNama();
        QueueStok*& q = antrean[nama];
        if (q == nullptr) q = new QueueStok(kapasitasPerBarang);

        if (q->penuh()) {                                   // decision "antrean penuh?"
            pesan = "Antrean " + nama + " penuh (maks " +
                std::to_string(q->getKapasitas()) + " batch). Barang ditolak.";
            delete b;
            return false;
        }
        std::string info = "[" + b->jenis() + "] " + nama + " x" +
            std::to_string(b->getJumlah()) + ", ED " + b->getTglED().teks();
        q->enqueue(b);
        pesan = "Batch masuk: " + info + " (antrean " + std::to_string(q->ukuran()) +
            "/" + std::to_string(q->getKapasitas()) + ")";
        return true;
    }

    // Barang keluar secara FIFO. Mengembalikan jumlah yang berhasil dikeluarkan.
    int keluar(const std::string& nama, int jumlahMinta, std::string& pesan) {
        std::map<std::string, QueueStok*>::iterator it = antrean.find(nama);
        if (it == antrean.end()) {
            pesan = "Stok " + nama + " tidak ada.";
            return 0;
        }
        QueueStok* q = it->second;
        int sisa = jumlahMinta;
        pesan = "Keluar " + nama + " x" + std::to_string(jumlahMinta) + " (FIFO):\r\n";

        while (sisa > 0 && !q->kosong()) {                  // loop: sisa > 0 dan stok ada
            Barang* b = q->terdepan();                      // batch paling lama
            int stokBatch = b->getJumlah();
            std::string ed = b->getTglED().teks();

            if (stokBatch <= sisa) {                        // batch habis -> dequeue
                sisa -= stokBatch;
                pesan += "  - Batch ED " + ed + " habis (" + std::to_string(stokBatch) + ")\r\n";
                q->dequeue();
            }
            else {                                        // batch cukup -> kurangi saja
                b->setJumlah(stokBatch - sisa);
                pesan += "  - Batch ED " + ed + " dikurangi " + std::to_string(sisa) +
                    ", sisa " + std::to_string(b->getJumlah()) + "\r\n";
                sisa = 0;
            }
        }

        if (q->kosong()) {                                  // bersihkan antrean kosong
            delete q;
            antrean.erase(it);
        }

        int terpenuhi = jumlahMinta - sisa;
        if (sisa > 0)
            pesan += "Stok kurang " + std::to_string(sisa) + " (terpenuhi " +
            std::to_string(terpenuhi) + ").";
        else
            pesan += "Selesai, terpenuhi " + std::to_string(terpenuhi) + ".";
        return terpenuhi;
    }

    std::vector<std::string> daftarNama() const {
        std::vector<std::string> hasil;
        for (std::map<std::string, QueueStok*>::const_iterator it = antrean.begin();
            it != antrean.end(); ++it)
            hasil.push_back(it->first);
        return hasil;
    }

    // Semua batch beserta statusnya, urut per nama lalu urutan FIFO
    std::vector<BarisStok> daftar(const Tanggal& hariIni) const {
        std::vector<BarisStok> hasil;
        for (std::map<std::string, QueueStok*>::const_iterator it = antrean.begin();
            it != antrean.end(); ++it) {
            QueueStok* q = it->second;
            for (int i = 0; i < q->ukuran(); i++) {
                Barang* b = q->ambil(i);
                BarisStok baris;
                baris.jenis = b->jenis();
                baris.nama = b->getNama();
                baris.jumlah = b->getJumlah();
                baris.ed = b->getTglED();
                baris.sisaHari = b->sisaHari(hariIni);

                if (baris.sisaHari < 0) baris.status = "KEDALUWARSA";
                else if (baris.sisaHari <= b->batasPeringatan()) baris.status = "HAMPIR ED";
                else baris.status = "Aman";
                hasil.push_back(baris);
            }
        }
        return hasil;
    }

    // Daftar peringatan: kedaluwarsa, hampir ED, dan stok menipis
    std::vector<std::string> peringatan(const Tanggal& hariIni, int stokMinimum) const {
        std::vector<std::string> hasil;
        std::vector<BarisStok> baris = daftar(hariIni);
        std::map<std::string, int> layak;                   // stok yang belum kedaluwarsa

        for (size_t i = 0; i < baris.size(); i++) {
            const BarisStok& b = baris[i];
            if (layak.find(b.nama) == layak.end()) layak[b.nama] = 0;

            std::string ket = b.nama + " x" + std::to_string(b.jumlah) +
                " (ED " + b.ed.teks() + ")";
            if (b.status == "KEDALUWARSA") {
                hasil.push_back("[KEDALUWARSA] " + ket + ", lewat " +
                    std::to_string(-b.sisaHari) + " hari");
            }
            else {
                layak[b.nama] += b.jumlah;
                if (b.status == "HAMPIR ED") {
                    std::string sisa = (b.sisaHari == 0) ? "hari ini"
                        : "tinggal " + std::to_string(b.sisaHari) + " hari";
                    hasil.push_back("[HAMPIR ED] " + ket + ", " + sisa);
                }
            }
        }
        for (std::map<std::string, int>::const_iterator it = layak.begin();
            it != layak.end(); ++it) {
            if (it->second < stokMinimum)
                hasil.push_back("[STOK MENIPIS] " + it->first + ": layak pakai " +
                    std::to_string(it->second) + " < minimum " +
                    std::to_string(stokMinimum));
        }
        return hasil;
    }
};