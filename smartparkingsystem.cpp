#include <iostream>
#include <fstream>

using namespace std;

#define HASH_SIZE 10
#define MAX_GRAPH 5

// STRUCT + POINTER + LINKED LIST + QUEUE
struct Kendaraan {
    char platNomor[50];
    char jenisKendaraan[30];
    char merkKendaraan[50];
    char tanggalMasuk[30];
    char jamMasuk[30];
    char tanggalKeluar[30];
    char jamKeluar[30];

    Kendaraan* next;
};

Kendaraan* kepala = NULL;        // Linked list kendaraan aktif
Kendaraan* riwayatKeluar = NULL; // Stack riwayat kendaraan keluar

 
// HASH TABLE
struct HashNode {
    char platNomor[50];
    Kendaraan* data;
    HashNode* next;
};

HashNode* hashTable[HASH_SIZE];
 
// BST + REKURSIF
struct BSTNode {
    Kendaraan* data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* rootBST = NULL;
 
// FUNGSI BANTU CHAR
void bersihkanInput() {
    cin.ignore(1000, '\n');
}

void salin(char tujuan[], const char sumber[]) {
    int i = 0;

    while(sumber[i] != '\0') {
        tujuan[i] = sumber[i];
        i++;
    }

    tujuan[i] = '\0';
}

bool sama(char a[], const char b[]) {
    int i = 0;

    while(a[i] != '\0' && b[i] != '\0') {
        if(a[i] != b[i]) {
            return false;
        }

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

int bandingkan(char a[], char b[]) {
    int i = 0;

    while(a[i] != '\0' && b[i] != '\0') {
        if(a[i] < b[i]) return -1;
        if(a[i] > b[i]) return 1;

        i++;
    }

    if(a[i] == '\0' && b[i] == '\0') return 0;
    if(a[i] == '\0') return -1;

    return 1;
}

void ambilField(char sumber[], char tujuan[], int& posisi) {
    int i = 0;

    while(sumber[posisi] != '|' && sumber[posisi] != '\0') {
        tujuan[i] = sumber[posisi];
        i++;
        posisi++;
    }

    tujuan[i] = '\0';

    if(sumber[posisi] == '|') {
        posisi++;
    }
}

// LINKED LIST + QUEUE
// Kendaraan masuk ditambahkan ke belakang linked list.
// Ini menunjukkan konsep QUEUE: data baru masuk dari belakang.
void tambahKeLinkedList(Kendaraan*& awal, Kendaraan* dataBaru) {
    dataBaru->next = NULL;

    if(awal == NULL) {
        awal = dataBaru;
    }
    else {
        Kendaraan* bantu = awal;

        while(bantu->next != NULL) {
            bantu = bantu->next;
        }

        bantu->next = dataBaru;
    }
}

int hitungJumlahKendaraan(Kendaraan* awal) {
    int jumlah = 0;

    Kendaraan* bantu = awal;

    while(bantu != NULL) {
        jumlah++;
        bantu = bantu->next;
    }

    return jumlah;
}
 
// FILE HANDLING / SIMPAN PERMANEN
void simpanDataKeFile() {
    ofstream file("data_kendaraan.txt");

    Kendaraan* bantu = kepala;

    while(bantu != NULL) {
        file << bantu->platNomor << "|"
             << bantu->jenisKendaraan << "|"
             << bantu->merkKendaraan << "|"
             << bantu->tanggalMasuk << "|"
             << bantu->jamMasuk << "|"
             << bantu->tanggalKeluar << "|"
             << bantu->jamKeluar << endl;

        bantu = bantu->next;
    }

    file.close();
}

void simpanRiwayatKeFile() {
    ofstream file("riwayat_kendaraan.txt");

    Kendaraan* bantu = riwayatKeluar;

    while(bantu != NULL) {
        file << bantu->platNomor << "|"
             << bantu->jenisKendaraan << "|"
             << bantu->merkKendaraan << "|"
             << bantu->tanggalMasuk << "|"
             << bantu->jamMasuk << "|"
             << bantu->tanggalKeluar << "|"
             << bantu->jamKeluar << endl;

        bantu = bantu->next;
    }

    file.close();
}

Kendaraan* buatNodeDariBaris(char baris[]) {
    Kendaraan* dataBaru = new Kendaraan;

    int posisi = 0;

    ambilField(baris, dataBaru->platNomor, posisi);
    ambilField(baris, dataBaru->jenisKendaraan, posisi);
    ambilField(baris, dataBaru->merkKendaraan, posisi);
    ambilField(baris, dataBaru->tanggalMasuk, posisi);
    ambilField(baris, dataBaru->jamMasuk, posisi);
    ambilField(baris, dataBaru->tanggalKeluar, posisi);
    ambilField(baris, dataBaru->jamKeluar, posisi);

    dataBaru->next = NULL;

    return dataBaru;
}

void bacaDataDariFile() {
    ifstream file("data_kendaraan.txt");

    if(!file) {
        return;
    }

    char baris[300];

    while(file.getline(baris, 300)) {
        if(baris[0] != '\0') {
            Kendaraan* dataBaru = buatNodeDariBaris(baris);
            tambahKeLinkedList(kepala, dataBaru);
        }
    }

    file.close();
}

void bacaRiwayatDariFile() {
    ifstream file("riwayat_kendaraan.txt");

    if(!file) {
        return;
    }

    char baris[300];

    while(file.getline(baris, 300)) {
        if(baris[0] != '\0') {
            Kendaraan* dataBaru = buatNodeDariBaris(baris);
            tambahKeLinkedList(riwayatKeluar, dataBaru);
        }
    }

    file.close();
}
 
// HASH TABLE UNTUK PENCARIAN PLAT NOMOR
int hashFunction(char plat[]) {
    int total = 0;
    int i = 0;

    while(plat[i] != '\0') {
        total += plat[i];
        i++;
    }

    return total % HASH_SIZE;
}

void kosongkanHashTable() {
    for(int i = 0; i < HASH_SIZE; i++) {
        HashNode* bantu = hashTable[i];

        while(bantu != NULL) {
            HashNode* hapus = bantu;
            bantu = bantu->next;
            delete hapus;
        }

        hashTable[i] = NULL;
    }
}

void tambahKeHashTable(Kendaraan* data) {
    int index = hashFunction(data->platNomor);

    HashNode* nodeBaru = new HashNode;

    salin(nodeBaru->platNomor, data->platNomor);

    nodeBaru->data = data;
    nodeBaru->next = NULL;

    if(hashTable[index] == NULL) {
        hashTable[index] = nodeBaru;
    }
    else {
        nodeBaru->next = hashTable[index];
        hashTable[index] = nodeBaru;
    }
}

void bangunHashTable() {
    kosongkanHashTable();

    Kendaraan* bantu = kepala;

    while(bantu != NULL) {
        tambahKeHashTable(bantu);
        bantu = bantu->next;
    }
}

Kendaraan* cariDiHashTable(char platCari[]) {
    int index = hashFunction(platCari);

    HashNode* bantu = hashTable[index];

    while(bantu != NULL) {
        if(sama(bantu->platNomor, platCari)) {
            return bantu->data;
        }

        bantu = bantu->next;
    }

    return NULL;
}

// BST + REKURSIF
// BST dipakai untuk menampilkan data terurut berdasarkan plat nomor.
BSTNode* buatNodeBST(Kendaraan* data) {
    BSTNode* nodeBaru = new BSTNode;

    nodeBaru->data = data;
    nodeBaru->left = NULL;
    nodeBaru->right = NULL;

    return nodeBaru;
}

BSTNode* insertBST(BSTNode* root, Kendaraan* data) {
    if(root == NULL) {
        return buatNodeBST(data);
    }

    if(bandingkan(data->platNomor, root->data->platNomor) < 0) {
        root->left = insertBST(root->left, data);
    }
    else {
        root->right = insertBST(root->right, data);
    }

    return root;
}

void bangunBST() {
    rootBST = NULL;

    Kendaraan* bantu = kepala;

    while(bantu != NULL) {
        rootBST = insertBST(rootBST, bantu);
        bantu = bantu->next;
    }
}

// REKURSIF
// Inorder traversal BST.
void inorderBST(BSTNode* root, int& nomor) {
    if(root == NULL) {
        return;
    }

    inorderBST(root->left, nomor);

    cout << nomor << ". "
         << root->data->platNomor << " | "
         << root->data->jenisKendaraan << " | "
         << root->data->merkKendaraan << " | "
         << root->data->tanggalMasuk << " | "
         << root->data->jamMasuk << endl;

    nomor++;

    inorderBST(root->right, nomor);
}

void hapusBST(BSTNode* root) {
    if(root == NULL) {
        return;
    }

    hapusBST(root->left);
    hapusBST(root->right);

    delete root;
}

// BST TERURUT BERDASARKAN PLAT NOMOR
void dataTerurutBST() {
    if(kepala == NULL) {
        cout << endl;
        cout << "Belum ada kendaraan parkir." << endl;
        return;
    }

    if(rootBST != NULL) {
        hapusBST(rootBST);
        rootBST = NULL;
    }

    bangunBST();
    cout << "No | Plat | Jenis | Merk | Tanggal | Jam" << endl;
    cout << "----------------------------------------" << endl;

    int nomor = 1;

    inorderBST(rootBST, nomor);
}

// TAMPIL DATA DENGAN PAGINATION
void tampilkanSatuHalaman(Kendaraan* awal, int halaman, int dataPerHalaman) {
    Kendaraan* bantu = awal;

    int mulai = halaman * dataPerHalaman;
    int akhir = mulai + dataPerHalaman;
    int index = 0;
    int nomor = mulai + 1;

    cout << "No | Plat | Jenis | Merk | Tanggal Masuk | Jam Masuk" << endl;
    cout << "------------------------------------------------------" << endl;

    while(bantu != NULL && index < akhir) {
        if(index >= mulai) {
            cout << nomor << ". "
                 << bantu->platNomor << " | "
                 << bantu->jenisKendaraan << " | "
                 << bantu->merkKendaraan << " | "
                 << bantu->tanggalMasuk << " | "
                 << bantu->jamMasuk << endl;

            nomor++;
        }

        bantu = bantu->next;
        index++;
    }
}

void tampilkanRiwayatSatuHalaman(Kendaraan* awal, int halaman, int dataPerHalaman) {
    Kendaraan* bantu = awal;

    int mulai = halaman * dataPerHalaman;
    int akhir = mulai + dataPerHalaman;
    int index = 0;
    int nomor = mulai + 1;

    cout << "No | Plat | Jenis | Merk | Masuk | Keluar" << endl;
    cout << "------------------------------------------------------" << endl;

    while(bantu != NULL && index < akhir) {
        if(index >= mulai) {
            cout << nomor << ". "
                 << bantu->platNomor << " | "
                 << bantu->jenisKendaraan << " | "
                 << bantu->merkKendaraan << " | "
                 << bantu->tanggalMasuk << " " << bantu->jamMasuk << " | "
                 << bantu->tanggalKeluar << " " << bantu->jamKeluar << endl;

            nomor++;
        }

        bantu = bantu->next;
        index++;
    }
}

// PILIH KENDARAAN DENGAN NEXT / BACK
int pilihKendaraanDenganPagination(Kendaraan* awal) {
    int totalData = hitungJumlahKendaraan(awal);
    int dataPerHalaman = 5;
    int totalHalaman = (totalData + dataPerHalaman - 1) / dataPerHalaman;
    int halaman = 0;
    char pilihan[20];

    if(awal == NULL) {
        return -1;
    }

    do {
        cout << endl;
        cout << "===== DAFTAR KENDARAAN PARKIR =====" << endl << endl;

        tampilkanSatuHalaman(awal, halaman, dataPerHalaman);

        cout << endl;
        cout << "Halaman " << halaman + 1 << " dari " << totalHalaman << endl;
        cout << "[n] Next | [b] Back | [q] Batal" << endl;
        cout << "Pilih menu/nomor kendaraan : ";
        cin >> pilihan;

        if(sama(pilihan, "n") || sama(pilihan, "N")) {
            if(halaman < totalHalaman - 1) {
                halaman++;
            }
        }
        else if(sama(pilihan, "b") || sama(pilihan, "B")) {
            if(halaman > 0) {
                halaman--;
            }
        }
        else if(sama(pilihan, "q") || sama(pilihan, "Q")) {
            return -1;
        }
        else {
            int nomor = 0;
            int i = 0;
            bool angka = true;

            while(pilihan[i] != '\0') {
                if(pilihan[i] < '0' || pilihan[i] > '9') {
                    angka = false;
                    break;
                }

                nomor = nomor * 10 + (pilihan[i] - '0');
                i++;
            }

            if(angka && nomor >= 1 && nomor <= totalData) {
                return nomor;
            }
            else {
                cout << "Nomor tidak valid!" << endl;
            }
        }

    } while(true);
}

Kendaraan* ambilKendaraanBerdasarkanNomor(int nomor, Kendaraan*& sebelum) {
    Kendaraan* bantu = kepala;
    sebelum = NULL;

    int hitung = 1;

    while(bantu != NULL && hitung < nomor) {
        sebelum = bantu;
        bantu = bantu->next;
        hitung++;
    }

    return bantu;
}
 
// SORTING MANUAL
// Sorting manual dipakai untuk jenis kendaraan, tanggal, dan jam.
void tukarData(Kendaraan* a, Kendaraan* b) {
    Kendaraan temp;

    salin(temp.platNomor, a->platNomor);
    salin(temp.jenisKendaraan, a->jenisKendaraan);
    salin(temp.merkKendaraan, a->merkKendaraan);
    salin(temp.tanggalMasuk, a->tanggalMasuk);
    salin(temp.jamMasuk, a->jamMasuk);
    salin(temp.tanggalKeluar, a->tanggalKeluar);
    salin(temp.jamKeluar, a->jamKeluar);

    salin(a->platNomor, b->platNomor);
    salin(a->jenisKendaraan, b->jenisKendaraan);
    salin(a->merkKendaraan, b->merkKendaraan);
    salin(a->tanggalMasuk, b->tanggalMasuk);
    salin(a->jamMasuk, b->jamMasuk);
    salin(a->tanggalKeluar, b->tanggalKeluar);
    salin(a->jamKeluar, b->jamKeluar);

    salin(b->platNomor, temp.platNomor);
    salin(b->jenisKendaraan, temp.jenisKendaraan);
    salin(b->merkKendaraan, temp.merkKendaraan);
    salin(b->tanggalMasuk, temp.tanggalMasuk);
    salin(b->jamMasuk, temp.jamMasuk);
    salin(b->tanggalKeluar, temp.tanggalKeluar);
    salin(b->jamKeluar, temp.jamKeluar);
}

void sortingBerdasarkanField(int jenisSort) {
    Kendaraan* i = kepala;

    while(i != NULL) {
        Kendaraan* j = i->next;

        while(j != NULL) {
            bool perluTukar = false;

            if(jenisSort == 2 && bandingkan(i->jenisKendaraan, j->jenisKendaraan) > 0) {
                perluTukar = true;
            }
            else if(jenisSort == 3 && bandingkan(i->tanggalMasuk, j->tanggalMasuk) > 0) {
                perluTukar = true;
            }
            else if(jenisSort == 4 && bandingkan(i->jamMasuk, j->jamMasuk) > 0) {
                perluTukar = true;
            }

            if(perluTukar) {
                tukarData(i, j);
            }

            j = j->next;
        }

        i = i->next;
    }

    simpanDataKeFile();
    bangunHashTable();

    cout << endl;
    cout << "Data berhasil diurutkan!" << endl;
}

void menuSorting() {
    int pilihan;

    do {
        cout << endl;
        cout << "===== MENU SORTING =====" << endl;
        cout << "1. Plat Nomor" << endl;
        cout << "2. Jenis Kendaraan" << endl;
        cout << "3. Tanggal Masuk" << endl;
        cout << "4. Jam Masuk" << endl;
        cout << "5. Kembali" << endl;

        cout << endl;
        cout << "Pilih : ";
        cin >> pilihan;

        switch(pilihan) {
            case 1:
                dataTerurutBST();
                break;

            case 2:
                sortingBerdasarkanField(2);
                break;

            case 3:
                sortingBerdasarkanField(3);
                cout << "Gunakan format tanggal YYYY-MM-DD agar urutan benar." << endl;
                break;

            case 4:
                sortingBerdasarkanField(4);
                cout << "Gunakan format jam HH:MM agar urutan benar." << endl;
                break;

            case 5:
                break;

            default:
                cout << "Pilihan sorting tidak tersedia!" << endl;
        }

    } while(pilihan != 5);
}

// MENU 1 - KENDARAAN MASUK
void kendaraanMasuk() {
    Kendaraan* kendaraanBaru = new Kendaraan;

    cout << endl;
    cout << "===== KENDARAAN MASUK =====" << endl << endl;

    bersihkanInput();

    cout << "Plat Nomor              : ";
    cin.getline(kendaraanBaru->platNomor, 50);

    cout << "Jenis Kendaraan         : ";
    cin.getline(kendaraanBaru->jenisKendaraan, 30);

    cout << "Merk Kendaraan          : ";
    cin.getline(kendaraanBaru->merkKendaraan, 50);

    cout << "Tanggal Masuk YYYY-MM-DD: ";
    cin.getline(kendaraanBaru->tanggalMasuk, 30);

    cout << "Jam Masuk HH:MM         : ";
    cin.getline(kendaraanBaru->jamMasuk, 30);

    salin(kendaraanBaru->tanggalKeluar, "-");
    salin(kendaraanBaru->jamKeluar, "-");

    kendaraanBaru->next = NULL;

    tambahKeLinkedList(kepala, kendaraanBaru);

    simpanDataKeFile();
    bangunHashTable();

    cout << endl;
    cout << "Kendaraan berhasil ditambahkan!" << endl;
}
 
// MENU 2 - KENDARAAN KELUAR
// STACK: kendaraan keluar disimpan ke riwayatKeluar bagian depan.
void kendaraanKeluar() {
    if(kepala == NULL) {
        cout << endl;
        cout << "Belum ada kendaraan yang parkir." << endl;
        return;
    }

    int nomorDipilih = pilihKendaraanDenganPagination(kepala);

    if(nomorDipilih == -1) {
        cout << endl;
        cout << "Proses dibatalkan." << endl;
        return;
    }

    Kendaraan* sebelum = NULL;
    Kendaraan* kendaraanDipilih = ambilKendaraanBerdasarkanNomor(nomorDipilih, sebelum);

    if(kendaraanDipilih == NULL) {
        cout << endl;
        cout << "Kendaraan tidak ditemukan!" << endl;
        return;
    }

    if(sebelum == NULL) {
        kepala = kendaraanDipilih->next;
    }
    else {
        sebelum->next = kendaraanDipilih->next;
    }

    bersihkanInput();

    cout << endl;
    cout << "Tanggal Keluar YYYY-MM-DD: ";
    cin.getline(kendaraanDipilih->tanggalKeluar, 30);

    cout << "Jam Keluar HH:MM         : ";
    cin.getline(kendaraanDipilih->jamKeluar, 30);

    cout << endl;
    cout << "===== DATA KENDARAAN KELUAR =====" << endl << endl;

    cout << "Plat Nomor      : " << kendaraanDipilih->platNomor << endl;
    cout << "Jenis Kendaraan : " << kendaraanDipilih->jenisKendaraan << endl;
    cout << "Merk Kendaraan  : " << kendaraanDipilih->merkKendaraan << endl;
    cout << "Tanggal Masuk   : " << kendaraanDipilih->tanggalMasuk << endl;
    cout << "Jam Masuk       : " << kendaraanDipilih->jamMasuk << endl;
    cout << "Tanggal Keluar  : " << kendaraanDipilih->tanggalKeluar << endl;
    cout << "Jam Keluar      : " << kendaraanDipilih->jamKeluar << endl;

    // STACK PUSH
    kendaraanDipilih->next = riwayatKeluar;
    riwayatKeluar = kendaraanDipilih;

    simpanDataKeFile();
    simpanRiwayatKeFile();
    bangunHashTable();

    cout << endl;
    cout << "Kendaraan berhasil keluar!" << endl;
}
 
// MENU 3 - DAFTAR KENDARAAN + SORTING + BST
void daftarKendaraan() {
    int totalData = hitungJumlahKendaraan(kepala);
    int dataPerHalaman = 5;
    int totalHalaman = (totalData + dataPerHalaman - 1) / dataPerHalaman;
    int halaman = 0;

    char pilihan[20];

    if(kepala == NULL) {
        cout << endl;
        cout << "Belum ada kendaraan parkir." << endl;
        return;
    }

    do {
        totalData = hitungJumlahKendaraan(kepala);
        totalHalaman = (totalData + dataPerHalaman - 1) / dataPerHalaman;

        cout << endl;
        cout << "===== DAFTAR KENDARAAN PARKIR =====" << endl << endl;

        tampilkanSatuHalaman(kepala, halaman, dataPerHalaman);

        cout << endl;
        cout << "Halaman " << halaman + 1 << " dari " << totalHalaman << endl;
        cout << "[n] Next | [b] Back | [s] Sorting | [q] Keluar" << endl;

        cout << "Pilih : ";
        cin >> pilihan;

        if(sama(pilihan, "n") || sama(pilihan, "N")) {
            if(halaman < totalHalaman - 1) {
                halaman++;
            }
        }
        else if(sama(pilihan, "b") || sama(pilihan, "B")) {
            if(halaman > 0) {
                halaman--;
            }
        }
        else if(sama(pilihan, "s") || sama(pilihan, "S")) {
            menuSorting();
            halaman = 0;
        }

    } while(!sama(pilihan, "q") && !sama(pilihan, "Q"));
}
 
// MENU 4 - SEARCHING + HASH TABLE
void cariKendaraan() {
    char platCari[50];

    bool ditemukan = false;

    cout << endl;
    cout << "===== CARI KENDARAAN =====" << endl << endl;

    bersihkanInput();

    cout << "Masukkan Plat Nomor : ";
    cin.getline(platCari, 50);

    bangunHashTable();

    Kendaraan* hasilHash = cariDiHashTable(platCari);

    if(hasilHash != NULL) {
        cout << endl;
        cout << "Kendaraan ditemukan di PARKIR AKTIF!" << endl << endl;

        cout << "Plat Nomor      : " << hasilHash->platNomor << endl;
        cout << "Jenis Kendaraan : " << hasilHash->jenisKendaraan << endl;
        cout << "Merk Kendaraan  : " << hasilHash->merkKendaraan << endl;
        cout << "Tanggal Masuk   : " << hasilHash->tanggalMasuk << endl;
        cout << "Jam Masuk       : " << hasilHash->jamMasuk << endl;
        cout << "Tanggal Keluar  : -" << endl;
        cout << "Jam Keluar      : -" << endl;

        ditemukan = true;
    }

    Kendaraan* bantu = riwayatKeluar;

    while(bantu != NULL) {
        if(sama(bantu->platNomor, platCari)) {
            cout << endl;
            cout << "Kendaraan ditemukan di RIWAYAT KELUAR!" << endl << endl;

            cout << "Plat Nomor      : " << bantu->platNomor << endl;
            cout << "Jenis Kendaraan : " << bantu->jenisKendaraan << endl;
            cout << "Merk Kendaraan  : " << bantu->merkKendaraan << endl;
            cout << "Tanggal Masuk   : " << bantu->tanggalMasuk << endl;
            cout << "Jam Masuk       : " << bantu->jamMasuk << endl;
            cout << "Tanggal Keluar  : " << bantu->tanggalKeluar << endl;
            cout << "Jam Keluar      : " << bantu->jamKeluar << endl;

            ditemukan = true;
        }

        bantu = bantu->next;
    }

    if(!ditemukan) {
        cout << endl;
        cout << "Kendaraan tidak ditemukan!" << endl;
    }
}

// MENU 5 - RIWAYAT KELUAR + DELETE
void hapusRiwayatBerdasarkanNomor(int nomor) {
    Kendaraan* bantu = riwayatKeluar;
    Kendaraan* sebelum = NULL;

    int hitung = 1;

    while(bantu != NULL && hitung < nomor) {
        sebelum = bantu;
        bantu = bantu->next;
        hitung++;
    }

    if(bantu == NULL) {
        cout << endl;
        cout << "Data riwayat tidak ditemukan!" << endl;
        return;
    }

    if(sebelum == NULL) {
        riwayatKeluar = bantu->next;
    }
    else {
        sebelum->next = bantu->next;
    }

    delete bantu;

    simpanRiwayatKeFile();

    cout << endl;
    cout << "Riwayat berhasil dihapus!" << endl;
}

void riwayatKendaraanKeluar() {
    int dataPerHalaman = 5;
    int halaman = 0;

    char pilihan[20];

    if(riwayatKeluar == NULL) {
        cout << endl;
        cout << "Belum ada riwayat kendaraan keluar." << endl;
        return;
    }

    do {
        int totalData = hitungJumlahKendaraan(riwayatKeluar);
        int totalHalaman = (totalData + dataPerHalaman - 1) / dataPerHalaman;

        if(halaman >= totalHalaman) {
            halaman = totalHalaman - 1;
        }

        cout << endl;
        cout << "===== RIWAYAT KENDARAAN KELUAR =====" << endl << endl;

        tampilkanRiwayatSatuHalaman(riwayatKeluar, halaman, dataPerHalaman);

        cout << endl;
        cout << "Halaman " << halaman + 1 << " dari " << totalHalaman << endl;
        cout << "[n] Next | [b] Back | [d] Delete | [q] Keluar" << endl;

        cout << "Pilih : ";
        cin >> pilihan;

        if(sama(pilihan, "n") || sama(pilihan, "N")) {
            if(halaman < totalHalaman - 1) {
                halaman++;
            }
        }
        else if(sama(pilihan, "b") || sama(pilihan, "B")) {
            if(halaman > 0) {
                halaman--;
            }
        }
        else if(sama(pilihan, "d") || sama(pilihan, "D")) {
            int nomorHapus;

            cout << "Masukkan nomor riwayat yang ingin dihapus : ";
            cin >> nomorHapus;

            if(nomorHapus >= 1 && nomorHapus <= totalData) {
                hapusRiwayatBerdasarkanNomor(nomorHapus);
            }
            else {
                cout << endl;
                cout << "Nomor tidak valid!" << endl;
            }

            if(riwayatKeluar == NULL) {
                cout << endl;
                cout << "Semua riwayat sudah terhapus." << endl;
                return;
            }
        }

    } while(!sama(pilihan, "q") && !sama(pilihan, "Q"));
}

// MENU 6 - INFO SLOT
void informasiSlotParkir() {
    int totalSlotMotor = 30;
    int totalSlotMobil = 20;

    int terisiMotor = 0;
    int terisiMobil = 0;

    Kendaraan* bantu = kepala;

    while(bantu != NULL) {
        if(sama(bantu->jenisKendaraan, "Motor") || sama(bantu->jenisKendaraan, "motor")) {
            terisiMotor++;
        }
        else if(sama(bantu->jenisKendaraan, "Mobil") || sama(bantu->jenisKendaraan, "mobil")) {
            terisiMobil++;
        }

        bantu = bantu->next;
    }

    cout << endl;
    cout << "===== INFORMASI SLOT PARKIR =====" << endl << endl;

    cout << "Total Slot Motor : " << totalSlotMotor << endl;
    cout << "Terisi Motor     : " << terisiMotor << endl;
    cout << "Sisa Slot Motor  : " << totalSlotMotor - terisiMotor << endl;

    cout << endl;

    cout << "Total Slot Mobil : " << totalSlotMobil << endl;
    cout << "Terisi Mobil     : " << terisiMobil << endl;
    cout << "Sisa Slot Mobil  : " << totalSlotMobil - terisiMobil << endl;
}

// MENU 7 - GRAPH
void graphJalurParkir() {
    char node[MAX_GRAPH][30] = {
        "Gerbang Masuk",
        "Parkir Motor",
        "Parkir Mobil",
        "Gerbang Keluar",
        "Pos Satpam"
    };

    int graph[MAX_GRAPH][MAX_GRAPH] = {
        {0, 1, 1, 0, 1},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0}
    };

    cout << endl;
    cout << "===== JALUR PARKIR =====" << endl << endl;

    cout << "Node:" << endl;

    for(int i = 0; i < MAX_GRAPH; i++) {
        cout << i << ". " << node[i] << endl;
    }

    cout << endl;
    cout << "Jalur:" << endl; //edge/jalur

    for(int i = 0; i < MAX_GRAPH; i++) {
        for(int j = 0; j < MAX_GRAPH; j++) {
            if(graph[i][j] == 1) {
                cout << node[i] << " -> " << node[j] << endl;
            }
        }
    }
}

// MENU UTAMA
void menuUtama() {
    int pilihan;

    do {
        cout << endl;
        cout << "===== SMART PARKING SYSTEM =====" << endl;
        cout << "1. Kendaraan Masuk" << endl;
        cout << "2. Kendaraan Keluar" << endl;
        cout << "3. Daftar Kendaraan Parkir" << endl;
        cout << "4. Cari Kendaraan" << endl;
        cout << "5. Riwayat Kendaraan Keluar" << endl;
        cout << "6. Informasi Slot Parkir" << endl;
        cout << "7. Jalur Parkir" << endl;
        cout << "8. Exit" << endl;

        cout << endl;
        cout << "Pilih menu : ";
        cin >> pilihan;

        switch(pilihan) {
            case 1:
                kendaraanMasuk();
                break;

            case 2:
                kendaraanKeluar();
                break;

            case 3:
                daftarKendaraan();
                break;

            case 4:
                cariKendaraan();
                break;

            case 5:
                riwayatKendaraanKeluar();
                break;

            case 6:
                informasiSlotParkir();
                break;

            case 7:
                graphJalurParkir();
                break;

            case 8:
                cout << endl;
                cout << "Terima kasih telah menggunakan SMART PARKING SYSTEM" << endl;
                break;

            default:
                cout << endl;
                cout << "Menu tidak tersedia!" << endl;
        }

    } while(pilihan != 8);
}

// MAIN PROGRAM
int main() {
    for(int i = 0; i < HASH_SIZE; i++) {
        hashTable[i] = NULL;
    }

    bacaDataDariFile();
    bacaRiwayatDariFile();

    bangunHashTable();

    menuUtama();

    kosongkanHashTable();

    if(rootBST != NULL) {
        hapusBST(rootBST);
        rootBST = NULL;
    }

    return 0;
}