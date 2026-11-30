#pragma once
// ============================================================
//  Gudangin - tampilan GUI (C++/CLI Windows Forms) - Modul 8
//  Semua kontrol dibuat lewat kode, jadi file ini TIDAK dibuka
//  lewat Designer. Logika stok ada di Stok.h.
// ============================================================
// Referensi assembly .NET (supaya project CLR Empty tidak perlu Add Reference manual)
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

#include "Stok.h"
#include <msclr/marshal_cppstd.h>

namespace GudanginKelxx {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class MyForm : public Form
    {
    public:
        MyForm()
        {
            gudang = new GudangStok(20);     // maks 20 batch per nama barang
            BuatTampilan();
            RefreshSemua();
            Catat("Program siap. Klik 'Isi data contoh' untuk mencoba cepat.");
        }

    protected:
        ~MyForm()
        {
            delete gudang;
            gudang = nullptr;
        }

    private:
        // ---------- Data ----------
        GudangStok* gudang;

        // ---------- Kontrol ----------
        ComboBox^ cmbJenis;
        TextBox^ txtNama;
        NumericUpDown^ nudJumlah;
        DateTimePicker^ dtpED;

        ComboBox^ cmbNamaKeluar;
        NumericUpDown^ nudKeluar;

        CheckBox^ chkSimulasi;
        DateTimePicker^ dtpSimulasi;
        NumericUpDown^ nudMinimum;
        Label^ lblHariIni;

        ListView^ lvStok;
        TextBox^ txtLog;

        bool layarPenuh;     // true saat mode layar penuh (F11)

        // ---------- Pembantu konversi string ----------
        static std::string KeStd(String^ s)
        {
            return msclr::interop::marshal_as<std::string>(s);
        }
        static String^ KeNet(const std::string& s)
        {
            return gcnew String(s.c_str());
        }

        // ---------- Pembantu tanggal ----------
        // "Hari ini" diambil dari jam sistem, atau dari tanggal simulasi bila dicentang
        DateTime HariIniDT()
        {
            if (chkSimulasi->Checked)
            {
                DateTime d = dtpSimulasi->Value;
                return d.Date;
            }
            return DateTime::Today;
        }
        static Tanggal KeTanggal(DateTime d)
        {
            return Tanggal(d.Day, d.Month, d.Year);
        }

        // ---------- Pembantu tampilan ----------
        void Tambah(Control^ induk, String^ teks, int x, int y)
        {
            Label^ l = gcnew Label();
            l->Text = teks;
            l->AutoSize = true;
            l->Location = System::Drawing::Point(x, y);
            induk->Controls->Add(l);
        }

        void Catat(String^ teks)
        {
            txtLog->AppendText(DateTime::Now.ToString("HH:mm:ss") + "  " + teks + "\r\n");
        }

        void Peringatkan(String^ teks)
        {
            MessageBox::Show(teks, "Input tidak valid",
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }

        // ---------- Membangun seluruh tampilan ----------
        void BuatTampilan()
        {
            this->Text = "Gudangin - Pemantau Stok";
            this->ClientSize = System::Drawing::Size(900, 660);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->StartPosition = FormStartPosition::CenterScreen;
            this->WindowState = FormWindowState::Maximized;
            this->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f);
            this->KeyPreview = true;     // supaya tombol F11 terbaca walau fokus di kontrol lain
            this->KeyDown += gcnew KeyEventHandler(this, &MyForm::form_KeyDown);

            // ===== Grup: Barang masuk =====
            GroupBox^ gbMasuk = gcnew GroupBox();
            gbMasuk->Text = "Barang masuk (enqueue)";
            gbMasuk->SetBounds(12, 12, 340, 215);
            this->Controls->Add(gbMasuk);

            Tambah(gbMasuk, "Jenis", 15, 33);
            cmbJenis = gcnew ComboBox();
            cmbJenis->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbJenis->Items->Add("Pangan (batas 7 hari)");
            cmbJenis->Items->Add("Obat (batas 30 hari)");
            cmbJenis->SelectedIndex = 0;
            cmbJenis->SetBounds(120, 30, 205, 26);
            gbMasuk->Controls->Add(cmbJenis);

            Tambah(gbMasuk, "Nama barang", 15, 71);
            txtNama = gcnew TextBox();
            txtNama->SetBounds(120, 68, 205, 26);
            gbMasuk->Controls->Add(txtNama);

            Tambah(gbMasuk, "Jumlah", 15, 109);
            nudJumlah = gcnew NumericUpDown();
            nudJumlah->Minimum = System::Decimal(1);
            nudJumlah->Maximum = System::Decimal(100000);
            nudJumlah->Value = System::Decimal(1);
            nudJumlah->SetBounds(120, 106, 205, 26);
            gbMasuk->Controls->Add(nudJumlah);

            Tambah(gbMasuk, "Tanggal ED", 15, 147);
            dtpED = gcnew DateTimePicker();
            dtpED->Format = DateTimePickerFormat::Short;
            dtpED->Value = DateTime::Today.AddDays(30);
            dtpED->SetBounds(120, 144, 205, 26);
            gbMasuk->Controls->Add(dtpED);

            Button^ btnMasuk = gcnew Button();
            btnMasuk->Text = "Tambah batch";
            btnMasuk->SetBounds(120, 176, 205, 32);
            btnMasuk->Click += gcnew EventHandler(this, &MyForm::btnMasuk_Click);
            gbMasuk->Controls->Add(btnMasuk);

            // ===== Grup: Barang keluar =====
            GroupBox^ gbKeluar = gcnew GroupBox();
            gbKeluar->Text = "Barang keluar (dequeue FIFO)";
            gbKeluar->SetBounds(12, 237, 340, 150);
            this->Controls->Add(gbKeluar);

            Tambah(gbKeluar, "Nama barang", 15, 33);
            cmbNamaKeluar = gcnew ComboBox();
            cmbNamaKeluar->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbNamaKeluar->SetBounds(120, 30, 205, 26);
            gbKeluar->Controls->Add(cmbNamaKeluar);

            Tambah(gbKeluar, "Jumlah keluar", 15, 71);
            nudKeluar = gcnew NumericUpDown();
            nudKeluar->Minimum = System::Decimal(1);
            nudKeluar->Maximum = System::Decimal(100000);
            nudKeluar->Value = System::Decimal(1);
            nudKeluar->SetBounds(120, 68, 205, 26);
            gbKeluar->Controls->Add(nudKeluar);

            Button^ btnKeluar = gcnew Button();
            btnKeluar->Text = "Keluarkan (FIFO)";
            btnKeluar->SetBounds(120, 104, 205, 32);
            btnKeluar->Click += gcnew EventHandler(this, &MyForm::btnKeluar_Click);
            gbKeluar->Controls->Add(btnKeluar);

            // ===== Grup: Pengaturan =====
            GroupBox^ gbAtur = gcnew GroupBox();
            gbAtur->Text = "Pengaturan";
            gbAtur->SetBounds(12, 397, 340, 175);
            this->Controls->Add(gbAtur);

            chkSimulasi = gcnew CheckBox();
            chkSimulasi->Text = "Mode simulasi tanggal";
            chkSimulasi->AutoSize = true;
            chkSimulasi->Location = System::Drawing::Point(15, 26);
            chkSimulasi->CheckedChanged += gcnew EventHandler(this, &MyForm::simulasi_Changed);
            gbAtur->Controls->Add(chkSimulasi);

            dtpSimulasi = gcnew DateTimePicker();
            dtpSimulasi->Format = DateTimePickerFormat::Short;
            dtpSimulasi->Value = DateTime::Today;
            dtpSimulasi->Enabled = false;
            dtpSimulasi->SetBounds(15, 54, 310, 26);
            dtpSimulasi->ValueChanged += gcnew EventHandler(this, &MyForm::simulasi_Changed);
            gbAtur->Controls->Add(dtpSimulasi);

            Tambah(gbAtur, "Stok minimum (layak pakai)", 15, 96);
            nudMinimum = gcnew NumericUpDown();
            nudMinimum->Minimum = System::Decimal(0);
            nudMinimum->Maximum = System::Decimal(100000);
            nudMinimum->Value = System::Decimal(10);
            nudMinimum->SetBounds(250, 93, 75, 26);
            gbAtur->Controls->Add(nudMinimum);

            lblHariIni = gcnew Label();
            lblHariIni->AutoSize = true;
            lblHariIni->Location = System::Drawing::Point(15, 134);
            gbAtur->Controls->Add(lblHariIni);

            // ===== Tombol utama =====
            Button^ btnPeringatan = gcnew Button();
            btnPeringatan->Text = "Cek peringatan";
            btnPeringatan->SetBounds(12, 582, 165, 36);
            btnPeringatan->Click += gcnew EventHandler(this, &MyForm::btnPeringatan_Click);
            this->Controls->Add(btnPeringatan);

            Button^ btnLihat = gcnew Button();
            btnLihat->Text = "Lihat stok";
            btnLihat->SetBounds(187, 582, 165, 36);
            btnLihat->Click += gcnew EventHandler(this, &MyForm::btnLihat_Click);
            this->Controls->Add(btnLihat);

            Button^ btnContoh = gcnew Button();
            btnContoh->Text = "Isi data contoh";
            btnContoh->SetBounds(12, 624, 340, 28);
            btnContoh->Click += gcnew EventHandler(this, &MyForm::btnContoh_Click);
            this->Controls->Add(btnContoh);

            // ===== Daftar stok =====
            lvStok = gcnew ListView();
            lvStok->View = System::Windows::Forms::View::Details;
            lvStok->FullRowSelect = true;
            lvStok->GridLines = true;
            lvStok->Columns->Add("Jenis", 70);
            lvStok->Columns->Add("Nama", 130);
            lvStok->Columns->Add("Jumlah", 60);
            lvStok->Columns->Add("Tgl ED", 85);
            lvStok->Columns->Add("Sisa hari", 65);
            lvStok->Columns->Add("Status", 100);
            lvStok->SetBounds(364, 12, 524, 380);
            this->Controls->Add(lvStok);

            // ===== Log aktivitas =====
            txtLog = gcnew TextBox();
            txtLog->Multiline = true;
            txtLog->ReadOnly = true;
            txtLog->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            txtLog->SetBounds(364, 402, 524, 250);
            this->Controls->Add(txtLog);

            // ===== Perilaku saat jendela diubah ukurannya =====
            // Daftar stok ikut melebar dan memanjang
            lvStok->Anchor = AnchorStyles::Top | AnchorStyles::Bottom |
                AnchorStyles::Left | AnchorStyles::Right;
            // Log menempel di bawah, ikut melebar
            txtLog->Anchor = AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
            // Tombol-tombol kiri bawah tetap menempel di bawah
            btnPeringatan->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            btnLihat->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            btnContoh->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;

            // Jendela tidak boleh lebih kecil dari ukuran awal
            this->MinimumSize = this->Size;
        }

        // ---------- Menyegarkan daftar stok dan pilihan nama ----------
        void RefreshSemua()
        {
            DateTime hariIni = HariIniDT();

            String^ ket;
            if (chkSimulasi->Checked) ket = " (simulasi)";
            else ket = " (jam sistem)";
            lblHariIni->Text = "Hari ini dipakai: " + hariIni.ToString("dd/MM/yyyy") + ket;

            // Daftar stok
            lvStok->BeginUpdate();
            lvStok->Items->Clear();
            std::vector<BarisStok> baris = gudang->daftar(KeTanggal(hariIni));
            for (size_t i = 0; i < baris.size(); i++)
            {
                const BarisStok& b = baris[i];
                ListViewItem^ item = gcnew ListViewItem(KeNet(b.jenis));
                item->SubItems->Add(KeNet(b.nama));
                item->SubItems->Add(Convert::ToString(b.jumlah));
                item->SubItems->Add(KeNet(b.ed.teks()));
                item->SubItems->Add(Convert::ToString(b.sisaHari));
                item->SubItems->Add(KeNet(b.status));

                if (b.status == "KEDALUWARSA")
                    item->BackColor = System::Drawing::Color::MistyRose;
                else if (b.status == "HAMPIR ED")
                    item->BackColor = System::Drawing::Color::LemonChiffon;

                lvStok->Items->Add(item);
            }
            lvStok->EndUpdate();

            // Pilihan nama pada grup "Barang keluar"
            String^ dipilih = nullptr;
            if (cmbNamaKeluar->SelectedItem != nullptr)
                dipilih = cmbNamaKeluar->SelectedItem->ToString();

            cmbNamaKeluar->Items->Clear();
            std::vector<std::string> nama = gudang->daftarNama();
            for (size_t i = 0; i < nama.size(); i++)
                cmbNamaKeluar->Items->Add(KeNet(nama[i]));

            if (dipilih != nullptr && cmbNamaKeluar->Items->Contains(dipilih))
                cmbNamaKeluar->SelectedItem = dipilih;
            else if (cmbNamaKeluar->Items->Count > 0)
                cmbNamaKeluar->SelectedIndex = 0;
        }

        // ---------- Event handler ----------
        void btnMasuk_Click(Object^ sender, EventArgs^ e)
        {
            std::string nama = KeStd(txtNama->Text->Trim());
            if (nama.empty())
            {
                Peringatkan("Nama barang tidak boleh kosong.");
                return;
            }

            int jumlah = Convert::ToInt32(nudJumlah->Value);
            DateTime ed = dtpED->Value;
            Tanggal tgl = KeTanggal(ed);

            Barang* b;
            if (cmbJenis->SelectedIndex == 0)
                b = new BarangPangan(nama, jumlah, tgl);
            else
                b = new Obat(nama, jumlah, tgl);

            std::string pesan;
            gudang->masuk(b, pesan);
            Catat(KeNet(pesan));

            txtNama->Clear();
            RefreshSemua();
        }

        void btnKeluar_Click(Object^ sender, EventArgs^ e)
        {
            if (cmbNamaKeluar->SelectedItem == nullptr)
            {
                Peringatkan("Belum ada barang yang dipilih. Tambahkan stok terlebih dahulu.");
                return;
            }

            std::string nama = KeStd(cmbNamaKeluar->SelectedItem->ToString());
            int jumlah = Convert::ToInt32(nudKeluar->Value);

            std::string pesan;
            gudang->keluar(nama, jumlah, pesan);
            Catat(KeNet(pesan));
            RefreshSemua();
        }

        void btnPeringatan_Click(Object^ sender, EventArgs^ e)
        {
            int minimum = Convert::ToInt32(nudMinimum->Value);
            std::vector<std::string> w = gudang->peringatan(KeTanggal(HariIniDT()), minimum);

            if (w.empty())
            {
                Catat("Cek peringatan: semua stok aman.");
                MessageBox::Show("Semua stok aman.", "Peringatan stok",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
                return;
            }

            std::string semua;
            for (size_t i = 0; i < w.size(); i++)
                semua += w[i] + "\r\n";

            Catat("Cek peringatan:\r\n" + KeNet(semua));
            MessageBox::Show(KeNet(semua), "Peringatan stok",
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }

        void btnLihat_Click(Object^ sender, EventArgs^ e)
        {
            RefreshSemua();
            Catat("Daftar stok diperbarui.");
        }

        void simulasi_Changed(Object^ sender, EventArgs^ e)
        {
            dtpSimulasi->Enabled = chkSimulasi->Checked;
            RefreshSemua();
        }

        // F11 = masuk / keluar layar penuh, Esc = keluar dari layar penuh
        void form_KeyDown(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::F11)
            {
                UbahLayarPenuh(!layarPenuh);
            }
            else if (e->KeyCode == Keys::Escape && layarPenuh)
            {
                UbahLayarPenuh(false);
            }
        }

        void UbahLayarPenuh(bool aktif)
        {
            if (aktif)
            {
                // Urutan ini penting supaya taskbar ikut tertutup
                this->WindowState = FormWindowState::Normal;
                this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
                this->WindowState = FormWindowState::Maximized;
            }
            else
            {
                this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
                this->WindowState = FormWindowState::Normal;
            }
            layarPenuh = aktif;
        }

        // Data contoh, tanggalnya relatif terhadap "hari ini" sehingga selalu ada
        // yang kedaluwarsa, hampir ED, dan aman
        void btnContoh_Click(Object^ sender, EventArgs^ e)
        {
            DateTime h = HariIniDT();
            std::string pesan;

            gudang->masuk(new Obat("Paracetamol", 50, KeTanggal(h.AddDays(-2))), pesan);
            gudang->masuk(new Obat("Paracetamol", 40, KeTanggal(h.AddDays(25))), pesan);
            gudang->masuk(new BarangPangan("Susu UHT", 20, KeTanggal(h.AddDays(3))), pesan);
            gudang->masuk(new BarangPangan("Susu UHT", 30, KeTanggal(h.AddDays(20))), pesan);
            gudang->masuk(new BarangPangan("Roti", 5, KeTanggal(h.AddDays(1))), pesan);

            Catat("Data contoh ditambahkan (5 batch).");
            RefreshSemua();
        }
    };
}