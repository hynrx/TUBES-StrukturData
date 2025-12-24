# Program Manajemen Jadwal Kuliah

Program ini adalah aplikasi berbasis C++ yang dirancang untuk memenuhi Tugas Besar mata kuliah Struktur Data. Program ini mengimplementasikan kombinasi struktur data **Binary Search Tree (BST)** dan **Multi Linked List** untuk mengelola data mata kuliah beserta jadwalnya.

## 👥 Anggota Kelompok

| Nama | NIM |
| :--- | :--- |
| **Setyo Nurgoro** | 103112400024 |
| **Hisyam Nurdiatmoko** | 103112400049 |
| **Mohammad Reyhan Aretha Fatin** | 103112400078 |
| **Muhammad Faris Rachmadi** | 103112400079 |

---

## 📚 Deskripsi Struktur Data

Program ini menggunakan relasi **Parent-Child** di mana:

### 1. Parent: Mata Kuliah (Binary Search Tree)
Data Mata Kuliah disimpan menggunakan struktur **BST**.
* **Pengurutan:** Data diurutkan secara otomatis berdasarkan `Kode Mata Kuliah`.
* **Keunggulan:** Memudahkan pencarian (*Searching*) dan menjaga data tetap terurut.
* **Data Tersimpan:** Kode MK, Nama MK, SKS, dan Array Ruang.

### 2. Child: Jadwal (Single Linked List)
Setiap node Mata Kuliah memiliki pointer yang menunjuk ke **Linked List** Jadwal.
* **Relasi:** One-to-Many (Satu Mata Kuliah dapat memiliki banyak jadwal).
* **Data Tersimpan:** Hari, Jam, dan Tipe (Teori/Praktikum).

---

## 🚀 Fitur Program

Program ini dilengkapi dengan fitur CRUD Lengkap:

1.  **Insert Data (Parent & Child)**
    * Menambah Mata Kuliah baru (Node BST).
    * Menambah Jadwal Kuliah (Node Linked List) ke mata kuliah tertentu.
    * Input Ruangan Teori & Praktikum.
2.  **View Data**
    * Menampilkan seluruh data secara *InOrder Traversal* (terurut dari kode terkecil ke terbesar).
3.  **Search**
    * Mencari detail Mata Kuliah berdasarkan Kode MK.
4.  **Update**
    * Mengubah Nama Mata Kuliah dan jumlah SKS.
5.  **Delete**
    * **Hapus Jadwal:** Menghapus sesi jadwal tertentu dari sebuah mata kuliah.
    * **Hapus Mata Kuliah:** Menghapus node mata kuliah dari BST beserta seluruh jadwalnya (Cascade Delete).
6.  **Reporting**
    * Menghitung total sesi jadwal pada satu mata kuliah.
    * Menghitung total SKS dari seluruh mata kuliah yang diambil (Rekursif).

---

## 🛠️ Cara Menjalankan Program

Pastikan Anda telah menginstal compiler C++ (seperti MinGW/G++).

1.  **Clone/Download** repositori ini.
2.  Buka terminal atau CMD di direktori folder.
3.  **Compile** program dengan perintah:
    ```bash
    g++ StrukturData.cpp -o JadwalKuliah
    ```
4.  **Jalankan** program:
    * **Windows:**
        ```bash
        JadwalKuliah.exe
        ```
    * **Mac/Linux:**
        ```bash
        ./JadwalKuliah
        ```

---

## 📝 Catatan Teknis
* Logika penghapusan Parent (BST) menangani 3 kasus: Node tanpa child (leaf), Node dengan 1 child, dan Node dengan 2 children (menggunakan *successor/predecessor*).
* Saat menghapus Parent, memori Child dibersihkan terlebih dahulu untuk mencegah *memory leak*.

---
*Tugas Besar Struktur Data - Telkom University*
