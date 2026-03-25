#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
using namespace std::chrono;

// ------------------------
// 算法1：平凡算法（逐列访问）
// ------------------------
void matrix_vector_dot_naive(const vector<vector<double>>& matrix,
                             const vector<double>& vec,
                             vector<double>& result) {
    int n = (int)matrix.size();
    fill(result.begin(), result.end(), 0.0);

    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < n; ++i) {
            result[j] += matrix[i][j] * vec[i];
        }
    }
}

// ------------------------
// 算法2：cache优化算法（按行访问）
// ------------------------
void matrix_vector_dot_cache(const vector<vector<double>>& matrix,
                             const vector<double>& vec,
                             vector<double>& result) {
    int n = (int)matrix.size();
    fill(result.begin(), result.end(), 0.0);

    for (int i = 0; i < n; ++i) {
        double vi = vec[i];
        for (int j = 0; j < n; ++j) {
            result[j] += matrix[i][j] * vi;
        }
    }
}

// ------------------------
// 算法3：cache + 4路循环展开
// ------------------------
void matrix_vector_dot_cache_unroll4(const vector<vector<double>>& matrix,
                                     const vector<double>& vec,
                                     vector<double>& result) {
    int n = (int)matrix.size();
    fill(result.begin(), result.end(), 0.0);

    for (int i = 0; i < n; ++i) {
        double vi = vec[i];
        int j = 0;

        for (; j + 3 < n; j += 4) {
            result[j]     += matrix[i][j]     * vi;
            result[j + 1] += matrix[i][j + 1] * vi;
            result[j + 2] += matrix[i][j + 2] * vi;
            result[j + 3] += matrix[i][j + 3] * vi;
        }

        for (; j < n; ++j) {
            result[j] += matrix[i][j] * vi;
        }
    }
}

// ------------------------
// 检查结果是否一致
// ------------------------
bool check_equal(const vector<double>& a, const vector<double>& b, double eps = 1e-9) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (fabs(a[i] - b[i]) > eps) return false;
    }
    return true;
}

// ------------------------
// 生成固定规则数据
// ------------------------
void generate_data(vector<vector<double>>& matrix, vector<double>& vec, int n) {
    matrix.assign(n, vector<double>(n));
    vec.assign(n, 0.0);

    for (int i = 0; i < n; ++i) {
        vec[i] = (i % 10) + 1;
        for (int j = 0; j < n; ++j) {
            matrix[i][j] = ((i + j) % 100) * 0.5 + 1.0;
        }
    }
}

// ------------------------
// 正确性测试
// ------------------------
void correctness_test() {
    int n = 4;
    vector<vector<double>> matrix = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };
    vector<double> vec = {1, 2, 3, 4};

    vector<double> r1(n, 0.0), r2(n, 0.0), r3(n, 0.0);

    matrix_vector_dot_naive(matrix, vec, r1);
    matrix_vector_dot_cache(matrix, vec, r2);
    matrix_vector_dot_cache_unroll4(matrix, vec, r3);

    cout << "===== Correctness Test =====" << endl;
    cout << "Expected: 90 100 110 120" << endl;

    cout << "Naive:         ";
    for (double x : r1) cout << x << " ";
    cout << endl;

    cout << "Cache:         ";
    for (double x : r2) cout << x << " ";
    cout << endl;

    cout << "Cache_Unroll4: ";
    for (double x : r3) cout << x << " ";
    cout << endl;

    bool ok = check_equal(r1, r2) && check_equal(r1, r3);
    cout << "Check: " << (ok ? "PASS" : "FAIL") << endl;
    cout << endl;
}

// ------------------------
// 单个算法计时
// ------------------------
template<typename Func>
long long benchmark_one(Func f,
                        const vector<vector<double>>& matrix,
                        const vector<double>& vec,
                        vector<double>& result,
                        int repeat) {
    auto start = high_resolution_clock::now();
    for (int r = 0; r < repeat; ++r) {
        f(matrix, vec, result);
    }
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

// ------------------------
// 主性能测试：三种算法对比
// ------------------------
void benchmark_algorithms() {
    cout << "===== Benchmark: Algorithms =====" << endl;
    cout << left
         << setw(10) << "n"
         << setw(10) << "repeat"
         << setw(15) << "naive(us)"
         << setw(15) << "cache(us)"
         << setw(18) << "unroll4(us)"
         << setw(15) << "cache_spd"
         << setw(15) << "unroll_spd"
         << endl;

    vector<int> sizes = {128, 256, 512, 768, 1024, 1280, 1536, 1792, 2048, 2560, 3072};

    for (int n : sizes) {
        vector<vector<double>> matrix;
        vector<double> vec;
        generate_data(matrix, vec, n);

        vector<double> r1(n, 0.0), r2(n, 0.0), r3(n, 0.0);

        int repeat = 1;
        if (n <= 256) repeat = 2000;
        else if (n <= 512) repeat = 500;
        else if (n <= 1024) repeat = 100;
        else if (n <= 2048) repeat = 20;
        else repeat = 5;

        long long t1 = benchmark_one(matrix_vector_dot_naive, matrix, vec, r1, repeat);
        long long t2 = benchmark_one(matrix_vector_dot_cache, matrix, vec, r2, repeat);
        long long t3 = benchmark_one(matrix_vector_dot_cache_unroll4, matrix, vec, r3, repeat);

        if (!check_equal(r1, r2) || !check_equal(r1, r3)) {
            cout << "Result mismatch at n = " << n << endl;
            return;
        }

        double speedup_cache = (t2 == 0) ? 0.0 : (double)t1 / (double)t2;
        double speedup_unroll = (t3 == 0) ? 0.0 : (double)t1 / (double)t3;

        cout << left
             << setw(10) << n
             << setw(10) << repeat
             << setw(15) << t1
             << setw(15) << t2
             << setw(18) << t3
             << setw(15) << fixed << setprecision(2) << speedup_cache
             << setw(15) << fixed << setprecision(2) << speedup_unroll
             << endl;
    }

    cout << endl;
}

int main() {
    correctness_test();
    benchmark_algorithms();
    return 0;
}