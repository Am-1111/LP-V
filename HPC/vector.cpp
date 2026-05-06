#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 200

int main() {

    // ================= VECTOR ADDITION =================
    int n = 1000000;
    vector<int> a(n), b(n), c(n), c_parallel(n);

    for (int i = 0; i < n; i++) {
        a[i] = i;
        b[i] = i * 2;
    }

    double start, end;

    // Sequential Vector Addition
    start = omp_get_wtime();
    for (int i = 0; i < n; i++) {
        c[i] = a[i] + b[i];
    }
    end = omp_get_wtime();
    cout << "Sequential Vector Add Time: " << end - start << " sec\n";

    // Parallel Vector Addition
    start = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        c_parallel[i] = a[i] + b[i];
    }
    end = omp_get_wtime();
    cout << "Parallel Vector Add Time: " << end - start << " sec\n";

    cout << "Sample Output: ";
    for (int i = 0; i < 5; i++) cout << c_parallel[i] << " ";
    cout << "\n\n";
    return 0;

}