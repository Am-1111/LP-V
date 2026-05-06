#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

// Generate random array
vector<int> generateArray(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000;
    return arr;
}

int main() {
    int n = 1000000; // large input for better comparison
    vector<int> arr = generateArray(n);

    int min_val, max_val;
    long long sum = 0;

    double start, end;

    // ---------- Sequential ----------
    start = omp_get_wtime();

    min_val = INT_MAX;
    max_val = INT_MIN;
    sum = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
        if (arr[i] > max_val) max_val = arr[i];
        sum += arr[i];
    }

    double avg = (double)sum / n;

    end = omp_get_wtime();

    cout << "Sequential Results:\n";
    cout << "Min: " << min_val << ", Max: " << max_val 
         << ", Sum: " << sum << ", Avg: " << avg << endl;
    cout << "Time: " << end - start << " sec\n\n";


    // ---------- Parallel ----------
    start = omp_get_wtime();

    min_val = INT_MAX;
    max_val = INT_MIN;
    sum = 0;

    #pragma omp parallel for reduction(min:min_val) reduction(max:max_val) reduction(+:sum)
    for (int i = 0; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
        if (arr[i] > max_val) max_val = arr[i];
        sum += arr[i];
    }

    avg = (double)sum / n;

    end = omp_get_wtime();

    cout << "Parallel Results:\n";
    cout << "Min: " << min_val << ", Max: " << max_val 
         << ", Sum: " << sum << ", Avg: " << avg << endl;
    cout << "Time: " << end - start << " sec\n";

    return 0;
}