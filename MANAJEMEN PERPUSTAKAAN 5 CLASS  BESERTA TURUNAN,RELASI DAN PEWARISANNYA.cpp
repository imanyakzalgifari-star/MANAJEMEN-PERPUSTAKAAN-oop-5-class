#include <iostream>
#include <vector>
#include <string>
using namespace std;

// CLASS 1: ORANG (CLASS INDUK)
class Orang {
protected:
    string nama;
    string alamat;

public:
    Orang(string n, string a) {
        nama = n;
        alamat = a;
    }

    virtual void tampilkanData() {
        cout << "Nama   : " << nama << endl;
        cout << "Alamat : " << alamat << endl;
    }

    string getNama() {
        return nama;
    }

    virtual ~Orang() {}
};

// CLASS 2: ANGGOTA (CLASS TURUNAN)
class Anggota : public Orang {
private:
    string idAnggota;

public:
    Anggota(string id, string n, string a)
        : Orang(n, a) {
        idAnggota = id;
    }

    void tampilkanData() override {
        cout << "ID Anggota : " << idAnggota << endl;
        Orang::tampilkanData();
    }
};

// CLASS 3: PETUGAS (CLASS TURUNAN)
class Petugas : public Orang {
private:
    string idPetugas;

public:
    Petugas(string id, string n, string a)
        : Orang(n, a) {
        idPetugas = id;
    }

    void tampilkanData() override {
        cout << "ID Petugas : " << idPetugas << endl;
        Orang::tampilkanData();
    }
};

// CLASS 4: BUKU
class Buku {
private:
    string kodeBuku;
    string judul;
    string penulis;
    bool tersedia;

public:
    Buku(string kode, string j, string p) {
        kodeBuku = kode;
        judul = j;
        penulis = p;
        tersedia = true;
    }

    string getKode() {
        return kodeBuku;
    }

    string getJudul() {
        return judul;
    }

    bool isTersedia() {
        return tersedia;
    }

    void setTersedia(bool status) {
        tersedia = status;
    }

    void tampilkanBuku() {
        cout << "Kode Buku : " << kodeBuku << endl;
        cout << "Judul     : " << judul << endl;
        cout << "Penulis   : " << penulis << endl;
        cout << "Status    : "
             << (tersedia ? "Tersedia" : "Dipinjam")
             << endl;
    }
};

// CLASS 5: PEMINJAMAN
class Peminjaman {
private:
    Anggota* anggota;
    Petugas* petugas;
    Buku* buku;
    bool sudahKembali;

public:
    // RELASI ANTARCLASS
    Peminjaman(Anggota* a, Petugas* p, Buku* b) {
        anggota = a;
        petugas = p;
        buku = b;
        sudahKembali = false;

        buku->setTersedia(false);
    }

    void tampilkanPeminjaman() {
        cout << "\n=== DATA PEMINJAMAN ===" << endl;
        cout << "Anggota : " << anggota->getNama() << endl;
        cout << "Petugas : " << petugas->getNama() << endl;
        cout << "Buku    : " << buku->getJudul() << endl;
        cout << "Status  : "
             << (sudahKembali ? "Sudah Kembali" : "Dipinjam")
             << endl;
    }

    void kembalikanBuku() {
        if (!sudahKembali) {
            buku->setTersedia(true);
            sudahKembali = true;
            cout << "Buku berhasil dikembalikan!" << endl;
        } else {
            cout << "Buku sudah dikembalikan!" << endl;
        }
    }
};

// PROGRAM UTAMA
int main() {
    vector<Buku> daftarBuku;
    vector<Peminjaman> daftarPeminjaman;

    // MEMBUAT OBJECT
    Anggota anggota1("A001", "Andi", "Mataram");
    Petugas petugas1("P001", "Budi", "Lombok");

    int pilihan;

    do {
        cout << "\n================================" << endl;
        cout << "    MANAJEMEN PERPUSTAKAAN" << endl;
        cout << "================================" << endl;
        cout << "1. Tambah Buku" << endl;
        cout << "2. Tampilkan Buku" << endl;
        cout << "3. Pinjam Buku" << endl;
        cout << "4. Tampilkan Peminjaman" << endl;
        cout << "5. Kembalikan Buku" << endl;
        cout << "6. Data Anggota" << endl;
        cout << "7. Data Petugas" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            string kode, judul, penulis;

            cout << "Kode Buku : ";
            cin >> kode;

            cout << "Judul Buku: ";
            cin.ignore();
            getline(cin, judul);

            cout << "Penulis   : ";
            getline(cin, penulis);

            bool duplikat = false;

            for (auto &b : daftarBuku) {
                if (b.getKode() == kode) {
                    duplikat = true;
                    break;
                }
            }

            if (!duplikat) {
                daftarBuku.emplace_back(kode, judul, penulis);
                cout << "Buku berhasil ditambahkan!" << endl;
            } else {
                cout << "Kode buku sudah digunakan!" << endl;
            }
        }

        else if (pilihan == 2) {
            if (daftarBuku.empty()) {
                cout << "Belum ada buku!" << endl;
            }

            for (auto &b : daftarBuku) {
                cout << "\n----------------" << endl;
                b.tampilkanBuku();
            }
        }

        else if (pilihan == 3) {
            string kode;
            bool ditemukan = false;

            cout << "Masukkan kode buku: ";
            cin >> kode;

            for (auto &b : daftarBuku) {
                if (b.getKode() == kode) {
                    ditemukan = true;

                    if (b.isTersedia()) {
                        daftarPeminjaman.emplace_back(
                            &anggota1, &petugas1, &b
                        );

                        cout << "Peminjaman berhasil!" << endl;
                    } else {
                        cout << "Buku sedang dipinjam!" << endl;
                    }

                    break;
                }
            }

            if (!ditemukan) {
                cout << "Buku tidak ditemukan!" << endl;
            }
        }

        else if (pilihan == 4) {
            if (daftarPeminjaman.empty()) {
                cout << "Belum ada peminjaman!" << endl;
            }

            for (auto &p : daftarPeminjaman) {
                p.tampilkanPeminjaman();
            }
        }

        else if (pilihan == 5) {
            if (daftarPeminjaman.empty()) {
                cout << "Belum ada peminjaman!" << endl;
            } else {
                int nomor;

                cout << "Nomor peminjaman: ";
                cin >> nomor;

                if (nomor >= 1 &&
                    nomor <= (int)daftarPeminjaman.size()) {
                    daftarPeminjaman[nomor - 1].kembalikanBuku();
                } else {
                    cout << "Nomor tidak valid!" << endl;
                }
            }
        }

        else if (pilihan == 6) {
            anggota1.tampilkanData();
        }

        else if (pilihan == 7) {
            petugas1.tampilkanData();
        }

        else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan program!"
                 << endl;
        }

        else {
            cout << "Pilihan tidak valid!" << endl;
        }

    } while (pilihan != 0);

    return 0;
}