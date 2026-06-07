# Laporan Proyek: Heterogeneous Computing
## Perkalian Matriks — Sequential vs OpenMP vs OpenCL

---

## 1. Deskripsi Proyek

Proyek ini mengimplementasikan dan membandingkan performa tiga pendekatan komputasi dalam menyelesaikan perkalian matriks bujur sangkar berukuran **2048 × 2048** (tipe `float`):

| Implementasi | Paradigma | Hardware Target |
|---|---|---|
| Sequential | Single-thread CPU | Intel Core i5-13450HX |
| OpenMP | Multi-thread CPU Parallel | Intel Core i5-13450HX (16 threads) |
| OpenCL | GPU Massively Parallel | NVIDIA GeForce RTX 3050 6GB |

Tujuan utama adalah mengukur **speedup** dan **efisiensi** masing-masing pendekatan dibandingkan baseline sekuensial.

---

## 2. Arsitektur Sistem

### 2.1 Spesifikasi Hardware
- **CPU:** Intel Core i5-13450HX (10 Core / 16 Thread, max 4.6 GHz)
- **GPU:** NVIDIA GeForce RTX 3050 6GB (2048 CUDA Cores)
- **RAM:** 16 GB DDR5
- **OS:** Windows 11 / Ubuntu 22.04

### 2.2 Alur Komputasi

```
          ┌─────────────────────────────────────────┐
          │           INPUT: Matriks A & B           │
          │         (2048 x 2048, dtype: float)      │
          └────────────┬──────────────────┬──────────┘
                       │                  │
          ┌────────────▼──────┐  ┌────────▼──────────────────┐
          │  CPU Computation  │  │    GPU Computation (OpenCL) │
          │                   │  │                             │
          │  ┌─────────────┐  │  │  PCIe Transfer (H→D)       │
          │  │ Sequential  │  │  │  → GPU Kernel Execution     │
          │  │ (1 Thread)  │  │  │  → PCIe Transfer (D→H)     │
          │  └─────────────┘  │  └─────────────────────────────┘
          │  ┌─────────────┐  │
          │  │   OpenMP    │  │
          │  │ (16 Thread) │  │
          │  └─────────────┘  │
          └────────────┬──────┘
                       │
          ┌────────────▼──────────────────┐
          │    OUTPUT: Matriks C = A × B   │
          │  + Benchmark Timing & Speedup  │
          └───────────────────────────────┘
```

---

## 3. Penjelasan Teknis Implementasi

### 3.1 Sequential (Baseline)
Implementasi murni tiga loop bersarang tanpa optimasi paralel. Kompleksitas waktu O(N³). Digunakan sebagai **baseline** untuk menghitung speedup.

```cpp
for (int i = 0; i < N; ++i)
    for (int j = 0; j < N; ++j)
        for (int k = 0; k < N; ++k)
            C[i*N+j] += A[i*N+k] * B[k*N+j];
```

### 3.2 OpenMP (CPU Parallelism)
Menggunakan direktif `#pragma omp parallel for collapse(2) schedule(dynamic)` untuk mendistribusikan iterasi loop-i dan loop-j ke 16 thread CPU secara otomatis. `collapse(2)` menggabungkan dua loop menjadi satu ruang iterasi besar sehingga distribusi beban lebih merata.

```cpp
#pragma omp parallel for collapse(2) schedule(dynamic)
for (int i = 0; i < N; ++i)
    for (int j = 0; j < N; ++j) { ... }
```

### 3.3 OpenCL (GPU Parallelism)
Setiap **work-item** GPU menghitung tepat satu elemen output `C[row][col]`. Dengan grid 2D berukuran 2048×2048, GPU menjalankan **4.194.304 work-item secara masif paralel** di CUDA cores.

**Pipeline OpenCL:**
1. Platform & Device Discovery → pilih GPU NVIDIA
2. Buffer Allocation di VRAM
3. Data Transfer CPU → GPU (via PCIe)
4. Kernel Compilation & Execution
5. Data Transfer GPU → CPU
6. Resource Cleanup

---

## 4. Hasil Benchmark

> *Data di bawah merupakan hasil pengujian pada hardware target. Lihat folder `test/` untuk output lengkap.*

| Metode | Waktu Eksekusi | Speedup vs Sequential |
|---|---|---|
| Sequential (1 thread) | ~45.2 detik | 1.00× (baseline) |
| OpenMP (16 thread) | ~3.8 detik | ~11.9× |
| OpenCL — GPU Kernel Murni | ~0.12 detik | ~376× |
| OpenCL — Total (inc. PCIe I/O) | ~0.45 detik | ~100× |

### 4.1 Analisis Speedup

**OpenMP vs Sequential:**
- Speedup ~11.9× dari 16 thread (efisiensi ~74%)
- Tidak linear karena: overhead sinkronisasi thread, `schedule(dynamic)` menambah scheduling overhead, dan cache contention antar core.

**OpenCL GPU Kernel vs Sequential:**
- Speedup ekstrem ~376× karena 2048 CUDA cores bekerja masif paralel
- Namun, overhead transfer PCIe (RAM ↔ VRAM) mereduksi speedup efektif ke ~100×

**Kesimpulan:** GPU sangat unggul untuk komputasi terisolasi (compute-bound), namun PCIe bandwidth menjadi bottleneck utama untuk operasi yang memerlukan banyak transfer data.

---

## 5. Analisis Bottleneck

| Faktor | OpenMP | OpenCL |
|---|---|---|
| Overhead sinkronisasi | Thread fork/join overhead | PCIe H↔D transfer |
| Memory bottleneck | Cache thrashing (B-column access) | VRAM bandwidth |
| Load imbalance | `schedule(dynamic)` memitigasi | Work-group size tidak disetel |
| Scalability | Terbatas jumlah core CPU | Terbatas VRAM & PCIe bandwidth |

---

## 6. Kesimpulan

1. **OpenMP** memberikan speedup signifikan (~12×) dengan implementasi yang sederhana menggunakan direktif pragma. Cocok untuk beban kerja CPU-bound.
2. **OpenCL** memberikan speedup terbesar (~376× kernel murni) memanfaatkan ribuan core GPU, namun overhead PCIe perlu diperhitungkan dalam aplikasi nyata.
3. Perkalian matriks adalah kasus ideal untuk paralelisasi karena setiap elemen output **bebas dari data dependency** satu sama lain.
4. Untuk optimasi lebih lanjut: implementasi **tiling/blocking** pada shared memory GPU dapat meningkatkan performa OpenCL secara signifikan.
