# Collision Simulation : Quadtree vs Brute Force

## 📝 Deskripsi Proyek

Proyek ini adalah simulasi fisika 2D (khususnya deteksi dan resolusi tabrakan) yang membandingkan dua pendekatan utama:

1.  **Brute Force (Kekuatan Penuh):** Memeriksa setiap pasangan bola (memiliki kompleksitas waktu $O(N^2)$).
2.  **Quadtree:** Menggunakan struktur data hierarkis untuk mempartisi ruang, mengurangi jumlah pemeriksaan tabrakan menjadi rata-rata $O(N \log N)$.

Tujuan utama proyek ini adalah untuk secara visual mendemonstrasikan efisiensi dan peningkatan kinerja yang signifikan dari struktur data **Quadtree** saat menangani sejumlah besar objek.

## ✨ Fitur Utama

* **Deteksi dan Resolusi Tabrakan:** Implementasi algoritma untuk mendeteksi kapan dua bola bertabrakan dan menyelesaikan tumpang tindih serta menghitung pantulan.
* **Perbandingan Kinerja:** Kemampuan untuk beralih antara mode **Brute Force** dan **Quadtree** secara *real-time* (menggunakan tombol `SPACE`), memungkinkan perbandingan Frame Per Second (FPS) secara langsung.
* **Mode Gravitasi:** Fitur opsional (diaktifkan/dinonaktifkan dengan tombol `G`) yang menambahkan akselerasi vertikal ke semua bola.
* **Penambahan Bola Dinamis:** Bola dapat ditambahkan ke simulasi dengan mengklik kiri pada jendela.
* **Visualisasi SFML:** Menggunakan pustaka **SFML** untuk rendering grafis yang cepat dan interaktif.

## 🛠️ Persyaratan dan Dependensi

* **Compiler C++:** Mendukung standar C++ modern (direkomendasikan GCC atau Clang).
* **Pustaka SFML (Simple and Fast Multimedia Library):** Diperlukan untuk modul grafis, jendela, dan input.
* **Lokasi Font:** Pastikan path font (`/home/him/Documents/ProjectStrukdat/src/include/arial.ttf`) sudah benar pada sistem Anda atau ganti dengan path font yang valid.
