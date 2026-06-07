<div align="center">

# ⚡ Heterogeneous Matrix Multiplication Benchmark
### *Perkalian Matriks: Sequential · OpenMP (CPU) · OpenCL (GPU)*

> 🏫 **Proyek UAS — Arsitektur dan Sistem Komputer**  
> S1 Kecerdasan Artifisial · Kelas 2025 · FMIPA · Universitas Negeri Surabaya

---

![Language](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=flat-square&logo=cplusplus)
![OpenMP](https://img.shields.io/badge/Parallel-OpenMP-4479A1?style=flat-square)
![OpenCL](https://img.shields.io/badge/GPU-OpenCL_3.0-E15234?style=flat-square)
![Platform](https://img.shields.io/badge/OS-Windows_11_%2F_Ubuntu_22.04-0078D6?style=flat-square&logo=windows)
![Compiler](https://img.shields.io/badge/Compiler-GCC_11.4-FFD700?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)

</div>

---

## 📌 Deskripsi Proyek

Proyek ini mengimplementasikan **perkalian matriks (GEMM)** berukuran **2048 × 2048** menggunakan tiga pendekatan komputasi yang berbeda, kemudian membandingkan performa, speedup, dan efisiensi masing-masing.

| # | File | Metode | Hardware Target |
|---|---|---|---|
| 1 | `src/main_sequential.cpp` | CPU Single-Thread (Baseline) | Intel Core i5-13450HX |
| 2 | `src/main_openmp.cpp` | CPU Multi-Thread — 16 Threads | Intel Core i5-13450HX |
| 3 | `src/main_opencl.cpp` | GPU Massively Parallel | NVIDIA GeForce RTX 3050 6GB |

---

## 👥 Penyusun Proyek

| No. | Nama | NIM |
|---|---|---|
| 1 | [Nama Anggota 1] | [NIM] |
| 2 | [Nama Anggota 2] | [NIM] |
| 3 | [Nama Anggota 3] | [NIM] |

**Dosen Pengampu:** Dr. Widi Aribowo, S.T., M.T. · Harmon Prayogi, M.Sc.

---

## 🚀 Fitur Utama

- ⏱️ Pengukuran waktu presisi tinggi — `std::chrono::high_resolution_clock`
- ✅ Verifikasi hasil otomatis pada setiap metode *(Ekspektasi C[0] = N × 1.5 × 2.0 = 6144.0)*
- 🖥️ OpenCL auto-detection GPU — prioritas NVIDIA discrete GPU
- 📊 Dual-timer OpenCL — memisahkan waktu *kernel murni* vs *total termasuk PCIe overhead*
- 🔧 Makefile lengkap untuk kompilasi dan eksekusi semua target

---

## 💻 Spesifikasi Hardware

| Komponen | Spesifikasi |
|---|---|
| **CPU** | Intel® Core™ i5-13450HX · 10 Core / 16 Thread · Turbo max 4.6 GHz |
| **GPU** | NVIDIA® GeForce RTX™ 3050 Laptop GPU · 6 GB GDDR6 · 2048 CUDA Cores |
| **RAM** | 16 GB DDR5 |
| **Compiler** | g++ GCC 11.4 · C++17 |
| **OpenCL** | NVIDIA OpenCL ICD Platform v3.0 |

---

## 📂 Struktur Repository

```
heterogeneous-matrix-benchmark/
├── README.md
├── Makefile
├── src/
│   ├── main_sequential.cpp   # Baseline single-thread
│   ├── main_openmp.cpp       # Multi-thread CPU (OpenMP)
│   ├── main_opencl.cpp       # GPU massively parallel (OpenCL)
│   └── kernel_matrix.cl      # OpenCL GPU kernel
├── docs/
│   ├── laporan.md            # Laporan analisis teknis
│   └── diagram.md            # Flowchart & diagram arsitektur
└── test/
    └── hasil_benchmark.md    # Hasil pengujian & tabel speedup
```

---

## ⚙️ Prasyarat

### Linux / WSL2 (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install -y g++ build-essential opencl-headers ocl-icd-opencl-dev nvidia-cuda-toolkit
```

### Windows (MSYS2)

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-opencl-headers mingw-w64-x86_64-opencl-icd
```

---

## 🏗️ Cara Build & Menjalankan

### Menggunakan Makefile

```bash
# Clone repository
git clone https://github.com/[username]/heterogeneous-matrix-benchmark.git
cd heterogeneous-matrix-benchmark

# Build semua target sekaligus
make all

# Build satu per satu
make sequential
make openmp
make opencl

# Jalankan semua benchmark
make run

# Bersihkan binary
make clean
```

### Kompilasi Manual

```bash
# Sequential
g++ -O2 -std=c++17 src/main_sequential.cpp -o bin/sequential
./bin/sequential

# OpenMP  (flag -fopenmp wajib)
g++ -O2 -std=c++17 -fopenmp src/main_openmp.cpp -o bin/openmp
./bin/openmp

# OpenCL  (flag -lOpenCL wajib)
# Jalankan dari root direktori agar src/kernel_matrix.cl terbaca
g++ -O2 -std=c++17 src/main_opencl.cpp -o bin/opencl -lOpenCL
./bin/opencl
```

---

## 📊 Contoh Output Program

### Sequential

```
==================================================
BENCHMARK SEKUENSIAL (CPU SINGLE-THREAD)
Ukuran Matriks: 2048 x 2048
==================================================
Waktu Eksekusi Sekuensial : 45.218374 detik
Hasil Verifikasi Sampel C[0]: 6144.000000 (Ekspektasi: 6144.0)
--------------------------------------------------
```

### OpenMP

```
==================================================
BENCHMARK PARALEL OpenMP (MULTI-THREAD CPU)
Target Hardware: Intel(R) Core(TM) i5-13450HX
Ukuran Matriks : 2048 x 2048
==================================================
Thread Maksimal Sistem  : 16 Threads
Thread yang Digunakan   : 16 Threads
--------------------------------------------------
Waktu Eksekusi OpenMP   : 3.812956 detik
Hasil Verifikasi Sampel C[0]: 6144.000000 (Ekspektasi: 6144.0)
--------------------------------------------------
```

### OpenCL

```
==================================================
BENCHMARK PARALEL OpenCL (MASSIVE GPU ACCELERATION)
Target Hardware: NVIDIA GeForce RTX 3050 6GB
Ukuran Matriks : 2048 x 2048
==================================================
Device Terdeteksi      : NVIDIA GeForce RTX 3050 Laptop GPU
--------------------------------------------------
Waktu Komputasi Murni GPU Core  : 0.121834 detik
Waktu Total (Termasuk I/O VRAM) : 0.453217 detik
Hasil Verifikasi Sampel C[0]    : 6144.000000 (Ekspektasi: 6144.0)
==================================================
```

---

## 📈 Ringkasan Hasil Benchmark

| Metode | Waktu Eksekusi | Speedup vs Sequential |
|---|---|---|
| Sequential (1 thread) | ~45.22 detik | 1.00× *(baseline)* |
| OpenMP (16 thread) | ~3.81 detik | **~11.9×** |
| OpenCL — Kernel Murni GPU | ~0.12 detik | **~376×** |
| OpenCL — Total (inc. PCIe I/O) | ~0.45 detik | **~100×** |

> Lihat `test/hasil_benchmark.md` untuk data lengkap dan analisis bottleneck.

---

## 🎬 Video Demo

▶️ **Link YouTube:** [https://youtu.be/XXXXXXXXXXXXXXX](https://youtu.be/XXXXXXXXXXXXXXX)

> Video berdurasi ±12 menit: perkenalan proyek, demo live eksekusi, penjelasan kode, analisis benchmark, dan kesimpulan.

---

## ⚠️ Troubleshooting

**GPU tidak terdeteksi OpenCL:**
```bash
nvidia-smi
ldconfig -p | grep libOpenCL
sudo apt install ocl-icd-libopencl1 && sudo ldconfig
```

**OpenMP tidak paralel:**
```bash
# Pastikan compile pakai -fopenmp
export OMP_NUM_THREADS=16
./bin/openmp
```

---

## 📜 Lisensi

Proyek akademik — UAS Genap 2025/2026, Universitas Negeri Surabaya. Dilisensikan di bawah [MIT License](LICENSE).

---

<div align="center">

**[www.unesa.ac.id](http://www.unesa.ac.id) · *"Growing with character"***

</div>
