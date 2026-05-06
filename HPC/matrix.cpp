// ================= MATRIX MULTIPLICATION =================
#include <iostream>
#include <omp.h>
using namespace std;
#define N 200
int main() {

    double start, end;
      
static int A[N][N], B[N][N], C[N][N], C_parallel[N][N];

    // Initialize
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = 1;
            B[i][j] = 1;
            C[i][j] = 0;
            C_parallel[i][j] = 0;
        }
    }

    // Sequential Matrix Multiplication
    start = omp_get_wtime();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    end = omp_get_wtime();
    cout << "Sequential Matrix Mul Time: " << end - start << " sec\n";

    // Parallel Matrix Multiplication
    start = omp_get_wtime();
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                C_parallel[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    end = omp_get_wtime();
    cout << "Parallel Matrix Mul Time: " << end - start << " sec\n";

    cout << "C_parallel[0][0] = " << C_parallel[0][0] << endl;

    return 0;
}