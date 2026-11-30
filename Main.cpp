
// tugas = Tampilkan, ubah, hapus data, helper validasi input

//di program aku make library ini  buat : 
#include <iostream> // buat input output
#include <fstream> // buat baca tulis file kamu nanti
#include <string> 
#include <iomanip> // biar tabel rapi aja

using namespace std;

// ini aku tambahin struct biar bisa olah datanya, kalau ada yang mau diubah, sesuaikan aja
// ini isinya ku samain sama file yang kamu kirim tadi 
struct Barang {
    string kode;
    string nama;
    string kategori;
    double harga; // ini aku pake double soalnya di file kamu ada harga yang make koma
    int stok;
    int stokMinimum;
    string kadaluarsa;
};

// ini juga nanti namanya bisa disesuikan sama yang di program kamu
const int MAX_BARANG = 100;
Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0; //menghitung berapa barang yang sudah dibaca dari file

// === VALIDASI ===

// meminta pengguna memasukkan teks dan memastikan teks tersebut tidak kosong.
string inputString(string pesan) {
    string nilai;

    do {
        cout << pesan;
        getline(cin, nilai);

        if (nilai.empty()) {
            cout << "Input tidak boleh kosong!\n";
        }

    } while (nilai.empty()); //Jika kosong, pengguna bakal disuruh mengulang

    return nilai;
}

//Validasi bilangan bulat positif
//emastikan harga dalam bentuk int atau stok tidak diisi dengan nilai yang tidak sesuai
int inputPositif(string pesan) { // ini make string biar
    string input;
    int nilai;
    bool valid;

    while (true) {
        cout << pesan;
        getline(cin, input);

        nilai = 0;
        valid = !input.empty(); // memastikan input tidak kosong

        for (int i = 0; i < input.length(); i++) { 

            if (input[i] < '0' || input[i] > '9') { // memastikan input hanya berisi angka 0-9, bukan huruf atau simbol lain
                valid = false;
                break;
            }

            nilai = nilai * 10 + (input[i] - '0'); //dikonversi dari karakter ke angka dan membentuk bilangan bulat
        }

        if (valid && nilai > 0) {
            return nilai;
        }

        cout << "Masukkan bilangan bulat positif!\n";
    }
}

double inputHarga(string pesan) {
    double nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai && nilai > 0) {
            cin.ignore(1000, '\n');
            return nilai;
        }

        cout << "Masukkan harga yang valid!\n";

        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// validasi tanggal kadaluarsa
bool validTanggal(string tanggal) {

    if (tanggal.length() != 10 ||
        tanggal[4] != '-' || tanggal[7] != '-') { // sesuai format YYYY-MM-DD
        return false;
    }

    for (int i = 0; i < 10; i++) {

        if (i != 4 && i != 7 &&
            (tanggal[i] < '0' || tanggal[i] > '9')) {
            return false;
        }
    }

    return true;
}

string inputTanggal(string pesan) {
    string tanggal;

    do {
        cout << pesan;
        getline(cin, tanggal);

        if (!validTanggal(tanggal)) {
            cout << "Gunakan format YYYY-MM-DD!\n";
        }

    } while (!validTanggal(tanggal));

    return tanggal;
}

void bacaFile() {
    ifstream file("data_barang.txt");

    string baris;
    string harga, stok, stokMinimum;

    // Melewati dua baris header
    getline(file, baris);
    getline(file, baris);

    while (jumlahBarang < MAX_BARANG) {

        Barang barangBaru;

        if (!getline(file, barangBaru.kode, ';')) {
            break;
        }

        getline(file, barangBaru.nama, ';');
        getline(file, barangBaru.kategori, ';');
        getline(file, harga, ';');
        getline(file, stok, ';');
        getline(file, stokMinimum, ';');
        getline(file, barangBaru.kadaluarsa);

        barangBaru.harga = stod(harga);
        barangBaru.stok = stoi(stok);
        barangBaru.stokMinimum = stoi(stokMinimum);

        daftarBarang[jumlahBarang] = barangBaru;
        jumlahBarang++;
    }

    file.close();
}

void simpanFile() {
    ofstream file("data_barang.txt");

    file << "# Database Toko Makmur Jaya\n";
    file << "# kode;nama;kategori;harga;stok;stok_minimum;kadaluarsa\n";

    for (int i = 0; i < jumlahBarang; i++) {

        file << daftarBarang[i].kode << ";"
             << daftarBarang[i].nama << ";"
             << daftarBarang[i].kategori << ";"
             << fixed << setprecision(2)
             << daftarBarang[i].harga << ";"
             << daftarBarang[i].stok << ";"
             << daftarBarang[i].stokMinimum << ";"
             << daftarBarang[i].kadaluarsa << endl;
    }

    file.close();

    cout << "Data berhasil disimpan!\n";
}

int cariIndeks(string kodeCari) {

    for (int i = 0; i < jumlahBarang; i++) {

        if (daftarBarang[i].kode == kodeCari) {
            return i;
        }
    }

    return -1;
}

void tampilkanData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n================ DATA BARANG ================\n";

    cout << left
         << setw(8) << "Kode"
         << setw(27) << "Nama"
         << setw(15) << "Kategori"
         << setw(13) << "Harga"
         << setw(8) << "Stok"
         << setw(12) << "Stok Min."
         << setw(15) << "Kadaluarsa" << endl;

    cout << string(98, '-') << endl;

    for (int i = 0; i < jumlahBarang; i++) {

        cout << left
             << setw(8) << daftarBarang[i].kode
             << setw(27) << daftarBarang[i].nama
             << setw(15) << daftarBarang[i].kategori
             << setw(13) << fixed << setprecision(2)
             << daftarBarang[i].harga
             << setw(8) << daftarBarang[i].stok
             << setw(12) << daftarBarang[i].stokMinimum
             << setw(15) << daftarBarang[i].kadaluarsa
             << endl;
    }
}

void ubahData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    string kodeCari = inputString("Masukkan kode barang: ");

    int indeks = cariIndeks(kodeCari);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    cout << "\nMasukkan data baru:\n";

    daftarBarang[indeks].nama =
        inputString("Nama         : ");

    daftarBarang[indeks].kategori =
        inputString("Kategori     : ");

    daftarBarang[indeks].harga =
        inputHarga("Harga        : ");

    daftarBarang[indeks].stok =
        inputPositif("Stok         : ");

    daftarBarang[indeks].stokMinimum =
        inputPositif("Stok minimum : ");

    daftarBarang[indeks].kadaluarsa =
        inputTanggal("Kadaluarsa   : ");

    simpanFile();

    cout << "Data berhasil diubah!\n";
}

void hapusData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    string kodeCari = inputString("Masukkan kode barang: ");

    int indeks = cariIndeks(kodeCari);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    for (int i = indeks; i < jumlahBarang - 1; i++) {
        daftarBarang[i] = daftarBarang[i + 1];
    }

    jumlahBarang--;

    simpanFile();

    cout << "Data berhasil dihapus!\n";
}

void tampilMenu() {
    cout << "\n===== TOKO MAKMUR JAYA =====\n"; //ini nama toko biar pengguna sendiri yang ubah, kamu kasih komen aja buat ganti sesuai nama tokonya
    cout << "1. Tambah Barang\n";
    cout << "2. Tampilkan Data\n";
    cout << "3. Ubah Data\n";
    cout << "4. Hapus Data\n";
    cout << "0. Keluar\n";
}


// PROGRAM UTAMA
int main() {

    bacaFile();

    int pilihan;

    do {
      tampilMenu();

      cout << "Pilih menu: ";

      if (!(cin >> pilihan)) {
         cout << "Input harus berupa angka!\n";

         cin.clear();
         cin.ignore(1000, '\n');

         continue;
      }

      cin.ignore(1000, '\n');

      switch (pilihan) {

            case 1:
                cout << "Menu tambah barang belum tersedia.\n";
                break;

            case 2:
                tampilkanData();
                break;

            case 3:
                ubahData();
                break;

            case 4:
                hapusData();
                break;

            case 0:
                cout << "Program selesai!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
      }

   } while (pilihan != 0);

   return 0;
}

//gak tau, aku ngantuk
