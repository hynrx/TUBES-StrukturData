#include <iostream>
#include <string>

using namespace std;

// 1. STRUKTUR DATA (BST + Multi Linked List) ===========================================================================

// Data Parent (Mata Kuliah)
struct MataKuliah {
    string kode; // Kode MK
    string nama; // Nama MK
    int sks; // Jumlah SKS
    string ruang[2]; // Array Ruang
};

// Definisi Pointer
typedef string infoJadwal; 
typedef struct NodeJadwal *adrJadwal;
typedef struct NodeMK *adrMK;

// Node Child (Jadwal - Linked List)
struct NodeJadwal { 
    infoJadwal info; // Hari dan Jam
    string tipe;     // Teori atau Praktikum
    adrJadwal next;
};

// Node Parent (Mata Kuliah - BST)
struct NodeMK {    
    MataKuliah info;
    adrMK left;
    adrMK right;
    adrJadwal firstJadwal; // Penghubung MK ke Jadwal
};

// 2. FUNGSI PEMBUATAN & INSERT =========================================================================================

// Create Node Parent (Kode MK, Nama MK, SKS)
adrMK createMK(string k, string n, int s) {
    adrMK P = new NodeMK;
    P->info.kode = k;
    P->info.nama = n;
    P->info.sks = s;
    P->info.ruang[0] = "-"; // Default kosong
    P->info.ruang[1] = "-"; // Default kosong
    P->left = NULL;
    P->right = NULL;
    P->firstJadwal = NULL;
    return P;
}

// Create Node Child (Jadwal)
adrJadwal createJadwal(string info, string tipe) {
    adrJadwal P = new NodeJadwal;
    P->info = info;
    P->tipe = tipe;
    P->next = NULL;
    return P;
}

// INSERT PARENT (BST Logic)
void insertMK(adrMK &root, adrMK newNode) {
    if (root == NULL) {
        root = newNode;
    } else if (newNode->info.kode < root->info.kode) {
        insertMK(root->left, newNode);
    } else if (newNode->info.kode > root->info.kode) {
        insertMK(root->right, newNode);
    } else {
        cout << "Kode Mata Kuliah " << newNode->info.kode << " udah ada!!" << endl;
    }
}

// SEARCH PARENT
adrMK searchMK(adrMK root, string kode) {
    if (root == NULL || root->info.kode == kode) {
        return root;
    }
    if (kode < root->info.kode) {
        return searchMK(root->left, kode);
    }
    return searchMK(root->right, kode);
}

// INSERT CHILD (Insert Last Linked List)
void insertLastJadwal(adrMK parent, string info, string tipe) {
    adrJadwal P = createJadwal(info, tipe);
    if (parent->firstJadwal == NULL) {
        parent->firstJadwal = P;
    } else {
        adrJadwal Q = parent->firstJadwal;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

// 3. FITUR UPDATE & DELETE (CRUD LENGKAP) ==============================================================================

// UPDATE DATA PARENT
void updateMK(adrMK root, string kode) {
    adrMK P = searchMK(root, kode);
    if (P == NULL) {
        cout << "Mata Kuliah tidak ada!!" << endl;
        return;
    }
    cout << "\n===| Update Mata Kuliah: " << P->info.nama << " |===" << endl;
    cout << "Nama Baru : "; getline(cin, P->info.nama);
    cout << "SKS Baru  : "; cin >> P->info.sks; cin.ignore();
    cout << "Data berhasil diUpdate" << endl;
}

// DELETE CHILD (Menghapus Jadwal)
void deleteJadwal(adrMK parent, int urutan) {
    if (parent == NULL || parent->firstJadwal == NULL) {
        cout << "Jadwal kosong!!" << endl;
        return;
    }

    adrJadwal P = parent->firstJadwal;
    adrJadwal prev = NULL;
    int counter = 1;

    while (P != NULL && counter < urutan) {
        prev = P;
        P = P->next;
        counter++;
    }

    if (P == NULL) {
        cout << "Nomor jadwal tidak valid!!" << endl;
    } else {
        if (prev == NULL) { 
            parent->firstJadwal = P->next;
        } else { 
            prev->next = P->next;
        }
        cout << "Jadwal '" << P->info << "' dihapus" << endl;
        delete P;
    }
}

// FUNGSI BANTU HAPUS SEMUA JADWAL (dijalankan sebelum delete MK)
void deleteAllChild(adrMK parent) {
    adrJadwal P = parent->firstJadwal;
    while (P != NULL) {
        adrJadwal temp = P;
        P = P->next;
        delete temp;
    }
    parent->firstJadwal = NULL;
}

// FUNGSI BANTU CARI NODE DENGAN VALUE TERKECIL (buat BST Delete)
adrMK findMin(adrMK node) {
    adrMK current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

// DELETE PARENT (Hapus MK)
adrMK deleteNodeMK(adrMK root, string kode) {
    if (root == NULL) return root;
    // Cari Node
    if (kode < root->info.kode) {
        root->left = deleteNodeMK(root->left, kode);
    } else if (kode > root->info.kode) {
        root->right = deleteNodeMK(root->right, kode);
    } else {
        // Panggil fungsi hapus semua jadwal
        deleteAllChild(root);

        // Proses Penghapusan Node BST
        // Kasus A: Node dengan 0 atau 1 child
        if (root->left == NULL) {
            adrMK temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            adrMK temp = root->left;
            delete root;
            return temp;
        }
        // Kasus B: Node dengan 2 children
        adrMK temp = findMin(root->right);
        root->info = temp->info; 

        root->firstJadwal = temp->firstJadwal; // Pindahkan pointer jadwal pengganti
        temp->firstJadwal = NULL; // Putuskan hubungan jadwal dari node lama men tidak terhapus di rekursif bawah

        root->right = deleteNodeMK(root->right, temp->info.kode);
    }
    return root;
}

// 4. LOGIKA INPUT JADWAL (REVISI) ======================================================================================

void menuInputJadwal(adrMK root) {
    string kode, jTeori, rTeori, jPrak, rPrak, tanyaPrak;
    cout << "=================================" << endl;
    cout << "Masukkan Kode Mata Kuliah: "; getline(cin, kode);
    cout << "=================================" << endl;
    adrMK P = searchMK(root, kode);

    if (P == NULL) {
        cout << "MK Tidak ada!!" << endl;
        return;
    }

    cout << "\n===| Input Jadwal untuk " << P->info.nama << " |===" << endl;
    
    // 1. Input Teori (Wajib)
    cout << "Cth. JADWAL : MINGGU 06.30 | RUANG : REK-905" << endl;
    cout << "Masukkan Jadwal Teori : "; getline(cin, jTeori);
    cout << "Masukkan Ruang Teori  : "; getline(cin, rTeori);
    
    // Simpan ke Data
    insertLastJadwal(P, jTeori, "Teori");
    P->info.ruang[0] = rTeori; // Update Array Parent Index 0

    // 2. Input Praktikum (Kalo ada)
    cout << "=================================" << endl;
    cout << "Apakah ada Praktikum? (y/n) : "; getline(cin, tanyaPrak);
    cout << "=================================" << endl;

    if (tanyaPrak == "y" || tanyaPrak == "Y") {
        cout << "Cth. JADWAL : SABTU 06.30 | RUANG : REK-905" << endl;
        cout << "Masukkan Jadwal Praktikum : "; getline(cin, jPrak);
        cout << "Masukkan Ruang Praktikum  : "; getline(cin, rPrak);
        
        // Simpan ke Data
        insertLastJadwal(P, jPrak, "Praktikum");
        P->info.ruang[1] = rPrak; // Update Array Parent Index 1
    } else {
        P->info.ruang[1] = "-";
    }

    cout << "Data Jadwal & Ruangan diSimpan!!" << endl;
    cout << "=================================" << endl;
}

// 5. FUNGSI VIEW & HITUNG

// Print (InOrder Traversal)
void printAll(adrMK root) {
    if (root != NULL) {
        printAll(root->left);
        cout << "=================================" << endl;
        cout << "Mata Kuliah: " << root->info.nama << " (" << root->info.kode << ") " 
             << root->info.sks << " SKS" << endl;
        cout << "Ruang Teori: " << root->info.ruang[0] << " | Ruang Prak: " << root->info.ruang[1] << endl;
        
        adrJadwal P = root->firstJadwal;
        int i = 1;
        if (P == NULL) cout << "Belum ada jadwal!!!" << endl;
        while (P != NULL) {
            cout << i++ << ". " << P->info << " (" << P->tipe << ")" << endl;
            P = P->next;
        }
        cout << "=================================" << endl;

        printAll(root->right);
    }
}

int hitungTotalSKS(adrMK root) {
    if (root == NULL) return 0;
    return root->info.sks + hitungTotalSKS(root->left) + hitungTotalSKS(root->right);
}

// Hitung jadwal per MK
void hitungJadwalMK(adrMK root, string kode) {
    adrMK P = searchMK(root, kode);
    if (P == NULL) {
        cout << "Mata Kuliah tidak ada!!" << endl;
    } else {
        int count = 0;
        adrJadwal Q = P->firstJadwal;
        while (Q != NULL) {
            count++;
            Q = Q->next;
        }
        cout << "Total Sesi Jadwal " << P->info.nama << ": " << count << endl;
    }
}

// 6. PROGRAM UTIMI

int main() {
    adrMK root = NULL;
    int pil, s, idx;
    string k, n, temp;

    do {
        cout << "\n===| MANAJEMEN JADWAL KULIAH |===" << endl;
        cout << "1. Tambah Mata Kuliah Baru" << endl;
        cout << "2. Tambah Jadwal Mata Kuliah" << endl;
        cout << "3. Tampilkan Semua Data" << endl;
        cout << "4. Cari Mata Kuliah" << endl;
        cout << "5. Update Data Mata Kuliah" << endl;
        cout << "6. Hapus Jadwal (Child)" << endl;
        cout << "7. Hapus Mata Kuliah (Parent)" << endl;
        cout << "8. Hitung Total Jadwal Satu MK" << endl;
        cout << "9. Hitung Total SKS Seluruh MK" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: "; cin >> pil; cin.ignore();

        switch (pil) {
        case 1:
            cout << "=================================" << endl;
            cout << "Kode MK : "; getline(cin, k);
            cout << "Nama MK : "; getline(cin, n);
            cout << "SKS     : "; cin >> s; cin.ignore();
            insertMK(root, createMK(k, n, s));
            cout << "Mata Kuliah Berhasil ditambah!!" << endl;
            cout << "=================================" << endl;
            break;

        case 2:
            menuInputJadwal(root);
            break;

        case 3:
            if (root == NULL) cout << "Data Kosong!!!" << endl;
            else printAll(root);
            break;

        case 4:
            cout << "=================================" << endl;
            cout << "Cari Kode MK: "; getline(cin, k);
            {
                adrMK found = searchMK(root, k);
                if (found == NULL) cout << "Tidak ada!!!" << endl;
                else {
                    cout << "Mata Kuliah: " << found->info.nama << " (" << found->info.sks << " SKS)" << endl;
                    cout << "Ruang Teori: " << found->info.ruang[0] << " | Ruang Praktikum: " << found->info.ruang[1] << endl;
                }
            }
            cout << "=================================" << endl;
            break;

        case 5:
            cout << "=================================" << endl;
            cout << "Mata Kuliah (update MK): "; getline(cin, k);
            updateMK(root, k);
            cout << "=================================" << endl;
            break;

        case 6:
            cout << "=================================" << endl;
            cout << "Mata Kuliah (hapus jadwal): "; getline(cin, k);
            {
                adrMK found = searchMK(root, k);
                if (found) {
                    adrJadwal J = found->firstJadwal;
                    int x = 1;
                    cout << "List Jadwal: " << found->info.nama << endl;
                    while(J){ cout << x++ << ". " << J->info << " (" << J->tipe << ")" << endl; J=J->next; }
                    cout << "Pilih Nomor Jadwal: "; cin >> idx; cin.ignore();
                    deleteJadwal(found, idx);
                } else {
                    cout << "MK Tidak ada!!!" << endl;
                }
            }
            cout << "=================================" << endl;
            break;

        case 7:
            cout << "=================================" << endl;
            cout << "Kode Mata Kuliah (hapus MK): "; getline(cin, k);
            root = deleteNodeMK(root, k);
            cout << "Mata Kuliah diHapus!!!" << endl;
            cout << "=================================" << endl;
            break;

        case 8:
            cout << "=================================" << endl;
            cout << "Kode Mata Kuliah: "; getline(cin, k);
            hitungJadwalMK(root, k);
            cout << "=================================" << endl;
            break;

        case 9:
            cout << "=================================" << endl;
            cout << "Total SKS Seluruh Mata Kuliah: " << hitungTotalSKS(root) << endl;
            cout << "=================================" << endl;
            break;

        default: cout << "PILIH YANG BENER!!!" << endl;
        }
    } while (pil != 0);

    return 0;
}