#include <iostream>
#include <string>
using namespace std;

struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;      
};

struct Siswa {
    string nomor;
    string pinjaman[2]; 
    int jumlah;         
};

enum Pilihan {
    LIHAT_TABEL,
    LIHAT_PINJAMAN,
    PINJAM,
    KEMBALIKAN,
    KELUAR,
    TIDAK_VALID
};

const int JUMLAH_BUKU = 4;
const int MAKS_PINJAM = 2;


Pilihan bacaPilihan(const string& input) {
    if (input.length() != 1) return TIDAK_VALID;
    char c = input[0];
    if (c == 'T' || c == 't') return LIHAT_TABEL;
    if (c == 'S' || c == 's') return LIHAT_PINJAMAN;
    if (c == 'P' || c == 'p') return PINJAM;
    if (c == 'K' || c == 'k') return KEMBALIKAN;
    if (c == 'L' || c == 'l') return KELUAR;
    return TIDAK_VALID;
}

void tampilkanMenu() {
    cout << "Pilihan menu:" << endl;
    cout << "1. Lihat tabel ('T')" << endl;
    cout << "2. Lihat pinjaman saya ('S')" << endl;
    cout << "3. Pinjam buku ('P')" << endl;
    cout << "4. Kembalikan buku ('K')" << endl;
    cout << "5. Keluar ('L')" << endl;
}

void tampilkanTabel(const Buku daftar[], int n) {
    cout << "ID | JUDUL  | PENGARANG  | PENERBIT  | TERSEDIA" << endl;
    cout << "-----------------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        cout << daftar[i].id << " | " << daftar[i].judul << " | "
             << daftar[i].pengarang << " | " << daftar[i].penerbit << " | ";
        if (daftar[i].tersedia) {
            cout << 1;
        } else {
            cout << 0;
        }
        cout << endl;
    }
    cout << endl;
}

void tampilkanPinjaman(const Siswa& siswa) {
    if (siswa.jumlah == 0) {
        cout << "Nomor siswa " << siswa.nomor << " sedang tidak ada peminjaman" << endl;
        return;
    }
    cout << "Nomor siswa " << siswa.nomor << " sedang meminjam buku ";
    for (int i = 0; i < siswa.jumlah; i++) {
        cout << siswa.pinjaman[i];
        if (i < siswa.jumlah - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

int cariBuku(const Buku daftar[], int n, const string& id) {
    for (int i = 0; i < n; i++) {
        if (daftar[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Mengembalikan posisi buku di daftar pinjaman 
int cariPinjaman(const Siswa& siswa, const string& id) {
    for (int i = 0; i < siswa.jumlah; i++) {
        if (siswa.pinjaman[i] == id) {
            return i;
        }
    }
    return -1;
}

// agar perubahan tersimpan
void pinjamBuku(Buku daftar[], int n, Siswa& siswa) {
    if (siswa.jumlah >= MAKS_PINJAM) {
        cout << "Anda sudah meminjam " << MAKS_PINJAM
             << " buku, mencapai batas maksimum peminjaman." << endl;
        return;
    }

    string id;
    cout << "Tulis ID buku yang akan dipinjam:" << endl;
    cout << "Your input: ";
    cin >> id;

    int idx = cariBuku(daftar, n, id);
    if (idx == -1) {
        cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar" << endl;
    } else if (!daftar[idx].tersedia) {
        cout << "Mohon maaf buku sedang dipinjam." << endl;
    } else {
        daftar[idx].tersedia = false;
        siswa.pinjaman[siswa.jumlah] = id;
        siswa.jumlah++;
        cout << "Siswa " << siswa.nomor << " telah berhasil meminjam buku "
             << id << endl;
    }
}

void kembalikanBuku(Buku daftar[], int n, Siswa& siswa) {
    if (siswa.jumlah == 0) {
        cout << "Anda tidak sedang meminjam buku" << endl;
        return;
    }

    string id;
    cout << "Tulis ID buku yang akan dikembalikan:" << endl;
    cout << "Your input: ";
    cin >> id;

    int posisi = cariPinjaman(siswa, id);
    if (posisi == -1) {
        cout << "Mohon maaf buku " << id << " tidak ada di daftar pinjaman Anda" << endl;
        return;
    }

    int idx = cariBuku(daftar, n, id);
    daftar[idx].tersedia = true;

    for (int i = posisi; i < siswa.jumlah - 1; i++) {
        siswa.pinjaman[i] = siswa.pinjaman[i + 1];
    }
    siswa.jumlah--;


    cout << "Siswa " << siswa.nomor << " telah berhasil mengembalikan buku "
         << id << endl;
}

int main() {
    Buku daftar[JUMLAH_BUKU] = {
        {"01", "Jerat-Jeritan", "A. Akbari", "Percetakan Trapss", true},
        {"02", "Panggul TEDI", "Kudori Atum", "Duta TEDI", false},
        {"03", "Si Entong", "Budi Santoso", "Penerbit SATU", false},
        {"04", "Ibu Aku Ingin Lulus", "Dewi Kusuma", "Cahaya Kusuma Press", false}
    };

    Siswa siswa;
    siswa.nomor = "007";
    siswa.jumlah = 2;
    siswa.pinjaman[0] = "02";
    siswa.pinjaman[1] = "04";

    cout << "Selamat datang di perpustakaan sekolah!" << endl;

    bool berjalan = true;
    while (berjalan) {
        tampilkanMenu();
        cout << "Your input: ";
        string input;
        cin >> input;
        cout << endl;

        Pilihan pilihan = bacaPilihan(input);

        switch (pilihan) {
            case LIHAT_TABEL:
                tampilkanTabel(daftar, JUMLAH_BUKU);
                break;
            case LIHAT_PINJAMAN:
                tampilkanPinjaman(siswa);
                cout << endl;
                break;
            case PINJAM:
                pinjamBuku(daftar, JUMLAH_BUKU, siswa);
                cout << endl;
                break;
            case KEMBALIKAN:
                kembalikanBuku(daftar, JUMLAH_BUKU, siswa);
                cout << endl;
                break;
            case KELUAR:
                berjalan = false;
                break;
            default:
                cout << "Input tidak ada di pilihan menu" << endl ;
                break;
        }
    }

    cout << "Program ditutup" << endl << endl;
    cout << "Terima kasih" << endl;
    return 0;
}    
