#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring> //dipake untuk strcmp
using namespace std;

struct dataKaryawan {
	int id;
	char nama[50];
	};
dataKaryawan krywn[100];

struct barang {
	char namaBarang[50];
	int harga;
	int stok;
	};
barang brg[50];
//jumlahKaryawan dan jumlahBarang mula mula bernilai 0
int jumlahKaryawan = 0;
int jumlahBarang = 0;

void menuUtama(){
    cout << setfill('=') << setw(15) <<""<< " Welcome to Cocoa Heaven " <<  setfill('=') << setw(15)<<" "<<endl;
    cout << "1. Login admin" << endl;
    cout << "2. Karyawan" << endl;
    cout << "3. Keluar" << endl;
    cout << setfill('=') << setw(53) << "" << endl;
    cout << "Masukkan pilihan menu: ";
}

void loginAdmin(){
	int pass;
	string usn ;
	bool loginBerhasil = false;
	while (loginBerhasil == false) {
	cout<<"Masukkan username anda : "<<endl;
	cin>>usn;
	cout<<"Masukkan password anda : "<<endl;
	cin>>pass;
	if(usn == "admin" && pass == 123){ //hanya bisa login jika pass dan usn nya 123 dan admin
		cout<<"Kamu etmin!"<<endl;
		loginBerhasil = true;
		}
	else {
		cout<<"Kamu bukan etmin!"<<endl;
		cout<<"Masukkan username anda :admin"<<endl;
		cout<<"Masukkan password anda :123"<<endl;
		cout<<"Mohon ulang!"<<endl;
		}
	}
}

void tambahData () {
	 cout << "Masukkan jumlah karyawan: ";
    cin >> jumlahKaryawan;
    FILE *arch = fopen("karyawan.txt", "w");
    if (arch == NULL) {  //Jika file tidak ada (belum pernah input data)
        cout << "Gagal membuat file!" << endl;
        return;
    }
    for (int i = 0; i < jumlahKaryawan; i++) {
		cin.ignore();
        cout << "\nData ke-" << i + 1 << endl;
        cout << "Nama karyawan :  "; 
        cin.getline((krywn + i)->nama, 50);
        cout << "ID karyawan  : "; cin>> ((krywn + i)->id);
        fprintf(arch, "%s %d\n", (krywn + i)->nama, (krywn + i)->id);
    }
    fclose(arch);
    cout << "\nData berhasil disimpan ke karyawan.txt!" << endl;
}

void lihatData () {
 cout << setfill('=') << setw(15) <<""<< " DATA KARYAWAN " <<  setfill('=') << setw(15)<<" "<<endl;
    FILE *arch = fopen("karyawan.txt", "r");
    if (arch == NULL) {
        cout << "File tidak ditemukan!" << endl;
        return;
    }
    cout << setfill(' '); 
    cout << "\n" << left << setw(20) << "Nama" << setw(15) << "ID"<< endl;
    cout << setfill('-') << setw(45) << "" << endl; 
    cout << setfill(' '); 
    jumlahKaryawan = 0; //jumlah karyawan sebelum diisi=0
    while (fscanf(arch, "%s %d", krywn[jumlahKaryawan].nama, &krywn[jumlahKaryawan].id) != EOF) 
    { cout << left << setw(20) << krywn[jumlahKaryawan].nama 
             << setw(15) << krywn[jumlahKaryawan].id << endl;
        jumlahKaryawan++;
    }
    fclose(arch);
}

void sequentialSearch() {
    int cariID;
    bool ketemu = false;
    cout << "Masukkan ID Karyawan yang dicari: "; cin >> cariID;
    for (int i = 0; i < jumlahKaryawan; i++) {
        if (krywn[i].id == cariID) {
            cout << "\n[Ditemukan!] Nama: " << krywn[i].nama << " | ID: " << krywn[i].id << endl;
            ketemu = true;
            break; 
        }
    }
    if (!ketemu) cout << "Data ID " << cariID << " tidak ditemukan." << endl;
}

void binarySearch() {
    int cariID;
    int low = 0, high = jumlahKaryawan - 1, mid;
    bool ketemu = false;
    cout << "Masukkan ID Karyawan yang dicari (Metode Binary): "; cin >> cariID;
    while (low <= high) {
        mid = (low + high) / 2;
        if (krywn[mid].id == cariID) {
            cout << "\n[Ditemukan!] Nama: " << krywn[mid].nama << " | ID: " << krywn[mid].id << endl;
            ketemu = true;
            break;
        } else if (krywn[mid].id < cariID) {
            low = mid + 1; 
        } else {
            high = mid - 1; 
        }
    }
    if (!ketemu) cout << "Data tidak ditemukan! (Pastikan data sudah di-sorting)." << endl;
}

void searchingData () {
    if (jumlahKaryawan == 0) {
        cout << "Data kosong! Silahkan lihat data (menu 2) dulu untuk memuat data dari file." << endl;
        return;
    }
    int pilCari;
    cout << "\n1. Sequential Search " << endl;
    cout << "2. Binary Search " << endl;
    cout << "Pilih metode pencarian: "; cin >> pilCari;
    if (pilCari == 1) sequentialSearch();
    else if (pilCari == 2) binarySearch();
    else cout << "Pilihan tidak valid!" << endl;
}
	
void menuAdmin (){
	int pilihmenu;
	do { 
	 cout << setfill('=') << setw(65) << "" << endl;
	 cout<<setfill(' ')<<setw(30)<< "Halo Etmin"<<setw(15)<<endl;
	 cout << setfill('=') << setw(65) << "" << endl;
	 cout <<"1. Tambah data karyawan" << endl;
     cout <<"2. Lihat data karyawan" << endl;
     cout <<"3. Searching data karyawan" << endl;
     cout <<"4. Logout" << endl;
	 cout << setfill('=') << setw(65) << "" << endl;    
	 cout <<"Pilih menu: " ;
	 cin>>pilihmenu;
	 if (pilihmenu == 1){
     tambahData();
}	 else if (pilihmenu == 2){
	 lihatData();
}    else if (pilihmenu == 3) {
	 searchingData();
}	 else if(pilihmenu == 4){
	 cout << "\nLogging out, kembali ke menu utama."<<endl;
}    else {
            cout << "Pilihan tidak valid!" << endl;
        }
}     while (pilihmenu != 4);
}

void tambahDatabarang () {
	 cout << "Masukkan jumlah barang: ";
    cin >> jumlahBarang;
    FILE *arch = fopen("barang.txt", "w");
    if (arch == NULL) {
        cout << "Gagal membuat file!" << endl;
        return;
    }
    for (int i = 0; i < jumlahBarang; i++) {
		cin.ignore();
        cout << "\nBarang ke-" << i + 1 << endl;
        cout << "Nama barang :  "; 
        cin.getline((brg + i)->namaBarang, 50);
        cout << "harga barang: "; cin>> ((brg + i)->harga);
        cout << "stok barang: "; cin>> ((brg + i)->stok);
        fprintf(arch, "%s %d %d\n", (brg + i)->namaBarang, (brg + i)->harga, (brg + i)->stok);
    }
    fclose(arch);
    cout << "\nData berhasil disimpan ke barang.txt!" << endl;
}

void bubbleSort() {
    for (int i = 0; i < jumlahBarang - 1; i++) {
        for (int j = 0; j < jumlahBarang - i - 1; j++) {
            if (brg[j].harga > brg[j+1].harga) {
                barang temp = brg[j];
                brg[j] = brg[j+1];
                brg[j+1] = temp;
            }
        }
    }
}

void quickSort(int low, int high) {
    int l = low, h = high;
    int pivot = brg[(low + high) / 2].harga;
    while (l <= h) {
        while (brg[l].harga > pivot) l++;   
        while (brg[h].harga < pivot) h--;
        if (l <= h) {
            barang temp = brg[l];
            brg[l] = brg[h];
            brg[h] = temp; //penukaran nilai
            l++;
            h--;
        }
    }
    if (low < h) quickSort(low, h);
    if (l < high) quickSort(l, high);
}

void lihatDatabarang () {
    FILE *arch = fopen("barang.txt","r");
    if (arch == NULL) {
        cout << "File barang tidak ditemukan!" << endl;
        return;
    }
    jumlahBarang = 0;
    while (fscanf(arch,"%s %d %d", brg[jumlahBarang].namaBarang, &brg[jumlahBarang].harga, &brg[jumlahBarang].stok) != EOF)
    {
        jumlahBarang++;
    }
    fclose(arch);
    int sorting;
    cout << "\nMetode Sorting Harga Barang\n";
    cout << "1. Ascending (Bubble Sort)\n";
    cout << "2. Descending (Quick Sort)\n";
    cout << "Pilih sorting : ";
    cin >> sorting;
    if (sorting == 1) {
        bubbleSort();
    }
    else if (sorting == 2) {
        quickSort(0, jumlahBarang - 1);
    }
    else {
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
    cout << "\n";
    cout << setfill('=') << setw(15) <<""<< " DATA BARANG " <<  setfill('=') << setw(15)<<" "<<endl;
    cout << left << setw(20) << "Nama Barang"
         << setw(10) << "Harga"
         << setw(10) << "Stok" << endl;
    cout << setfill('-') << setw(45) << "" << endl;
    for (int i = 0; i < jumlahBarang; i++) {
        cout << setfill(' ');
        cout << left << setw(20) << brg[i].namaBarang
             << setw(10) << brg[i].harga
             << setw(10) << brg[i].stok << endl;
    }
}

void editData () {
    char cariNama[50];
    bool ditemukan = false;
    cout << setfill('=') << setw(15) <<""<< " EDIT DATA BARANG " <<  setfill('=') << setw(15)<<" "<<endl;
    cout << "Masukkan nama barang yang akan diedit: ";
    cin.ignore();
    cin.getline(cariNama, 50);
    for (int i = 0; i < jumlahBarang; i++) {
        if (strcmp((brg + i)->namaBarang, cariNama) == 0) {
            ditemukan = true;
            cout << "\nData Lama Ditemukan:" << endl;
            cout << "Nama barang : " << (brg + i)->namaBarang << endl;
            cout << "Harga barang: " << (brg + i)->harga << endl;
            cout << "Stok barang: " << (brg + i)->stok << endl;
            cout << "\n--- Masukkan Data Baru ---" << endl;
            cout << "Nama barang Baru: "; cin.getline((brg + i)->namaBarang, 50);
            cout << "Harga barang Baru: "; cin >> (brg + i)->harga;
            cout << "Stok barang Baru: "; cin >> (brg + i)->stok;
            break; 
        }
    }
    if (ditemukan) {
        FILE *arch = fopen("barang.txt", "w");
        for (int k = 0; k < jumlahBarang; k++) {
            fprintf(arch, "%s %d %d\n", brg[k].namaBarang, brg[k].harga, brg[k].stok);
        }
        fclose(arch);
        cout << "\nData berhasil diperbarui di barang.txt!" << endl;
    } else {
        cout << "\nBarang dengan nama '" << cariNama << "' tidak ditemukan." << endl;
    }
}
	
void sequential() {
    char carinamabarang[50];
    bool found = false;
    cout << "Masukkan nama barang yang dicari: "; 
    cin.ignore();
    cin.getline(carinamabarang, 50);
    for (int i = 0; i < jumlahBarang; i++) {
        if (strcmp(brg[i].namaBarang, carinamabarang) == 0) {
            cout << "\n[Ditemukan!] Nama: " << brg[i].namaBarang << " | harga: " << brg[i].harga  << " | stok: " << brg[i].stok << endl;
            found = true;
            break; 
        }
    }
    if (!found) cout << "nama barang " << carinamabarang << " tidak ditemukan." << endl;
}

void binary() {
	//untuk mengecek data apakah koosong atau tidak
	if (jumlahBarang == 0) {
        cout << "[ERROR] Data masih kosong! Silahkan input data terlebih dahulu.\n";
        return;
    }
    char carinamabarang[50];
    int low = 0, high = jumlahBarang - 1, mid;
    bool found = false;
    cout << "Masukkan nama barang yang dicari (Metode Binary): "; 
    cin.ignore();
    cin.getline(carinamabarang, 50);
    while (low <= high) {
        mid = (low + high) / 2;
        if (strcmp(brg[mid].namaBarang, carinamabarang) == 0) {
            cout << "\nDitemukan, Nama barang: " << brg[mid].namaBarang << " | harga: " << brg[mid].harga <<" | stok: " << brg[mid].stok << endl;
            found = true;
            break;
        } else if (strcmp(brg[mid].namaBarang, carinamabarang) < 0) {
            low = mid + 1; 
        } else {
            high = mid - 1; 
        }
    }
    if (!found) cout << "Data tidak ditemukan (Pastikan data sudah disorting)." << endl;
}

void searchingBarang () {
    if (jumlahBarang == 0) {
        cout << "Data kosong, silahkan lihat data (menu 2) dulu untuk memuat data dari file." << endl;
        return;
    }
    int pilihCari;
    cout << "\n1. Sequential Search " << endl;
    cout << "2. Binary Search " << endl;
    cout << "Pilih metode pencarian: "; cin >> pilihCari; //memilih salah satu metode pencarian
    if (pilihCari == 1) sequential();
    else if (pilihCari == 2) binary();
    else cout << "Pilihan tidak valid!" << endl;
}

void menuKaryawan(){
	int opsi;
	do{
	 cout << setfill('=') << setw(65) << "" << endl;
	 cout<<setfill(' ')<<setw(30)<< "Halo karyawan"<<setw(15)<<endl;
	 cout << setfill('=') << setw(65) << "" << endl;
	 cout <<"1. Tambah data barang" << endl;
     cout <<"2. Lihat data barang" << endl;
     cout <<"3. Edit data barang" << endl;
     cout <<"4. cari data barang" << endl;
     cout <<"5. Logout" << endl;
	 cout << setfill('=') << setw(65) << "" << endl;    
	 cout <<"Pilih menu: " ;
	 cin>>opsi;
	 if (opsi == 1){
		 tambahDatabarang();
		 }
     else if (opsi == 2){
		 lihatDatabarang();
		 }
	 else if (opsi == 3){
		 editData();
		 }
	else if (opsi == 4){
		searchingBarang();
		}
	else if(opsi == 5){
	 cout << "\nLogging out, kembali ke menu utama."<<endl;
}    else {
            cout << "Pilihan tidak valid!" << endl;
        }
	} while (opsi != 5);
}

int main()
{
	int pilih;
	do {
        menuUtama();
        cin >> pilih;
        if (pilih == 1) {
            loginAdmin();
            menuAdmin(); // memastikan menuAdmin() memanggil fungsi-fungsi admin
        } else if (pilih == 2) {
            menuKaryawan();
        } else if (pilih == 3) {
            cout << "Keluar Program" << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;
        }
    } while (pilih != 3);
    
	return 0;
}
