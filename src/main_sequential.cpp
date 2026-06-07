#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>

// Ukuran default matriks N x N (dapat diubah saat pengujian benchmark)
#define N 2048

void matrixMultiplySequential(const std::vector<float>& A, const std::vector<float>& B, std::vector<float>& C) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            float sum = 0.0f;
            for (int k = 0; k < N; ++k) {
                sum += A[i * N + k] * B[k * N + j];
            }
            C[i * N + j] = sum;
        }
    }
}

int main() {
    std::cout << "==================================================\n";
    std::cout << "BENCHMARK SEKUENSIAL (CPU SINGLE-THREAD)\n";
    std::cout << "Ukuran Matriks: " << N << " x " << N << "\n";
    std::cout << "==================================================\n";

    // Alokasi memori matriks 1D berukuran N*N (Row-Major Order)
    std::vector<float> h_A(N * N, 1.5f); 
    std::vector<float> h_B(N * N, 2.0f);
    std::vector<float> h_C(N * N, 0.0f);

    // Pencatatan waktu resolusi tinggi
    auto start = std::chrono::high_resolution_clock::now();
    matrixMultiplySequential(h_A, h_B, h_C);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = end - start;
    
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Waktu Eksekusi Sekuensial : " << elapsed.count() << " detik\n";
    std::cout << "Hasil Verifikasi Sampel C[0]: " << h_C[0] << " (Ekspektasi: " << (float)N * 1.5f * 2.0f << ")\n";
    std::cout << "--------------------------------------------------\n\n";

    return 0;
}
