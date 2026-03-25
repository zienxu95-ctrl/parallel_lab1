#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cmath>

using namespace std;
using namespace std::chrono;

// ------------------------
// 算法1：平凡链式累加
// ------------------------
double sum_naive(const vector<double>& a) {
    double s = 0.0;
    for (int i = 0; i < (int)a.size(); ++i) {
        s += a[i];
    }
    return s;
}

// ------------------------
// 算法2：两路链式累加
// 减少单条依赖链长度
// ------------------------
double sum_two_chain(const vector<double>& a) {
    double s1 = 0.0, s2 = 0.0;
    int i = 0, n = (int)a.size();

    for (; i + 1 < n; i += 2) {
        s1 += a[i];
        s2 += a[i + 1];
    }
    for (; i < n; ++i) {
        s1 += a[i];
    }
    return s1 + s2;
}

// ------------------------
// 算法3：四路链式 + 4路展开
// 对应进阶1（unroll）
// ------------------------
double sum_four_chain_unroll4(const vector<double>& a) {
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    int i = 0, n = (int)a.size();

    for (; i + 3 < n; i += 4) {
        s0 += a[i];
        s1 += a[i + 1];
        s2 += a[i + 2];
        s3 += a[i + 3];
    }
    for (; i < n; ++i) {
        s0 += a[i];
    }
    return s0 + s1 + s2 + s3;
}

// ------------------------
// 算法4：原地树形归约
// 比基础版反复创建vector更高效
// ------------------------
double sum_tree_inplace(vector<double> a) {
    int n = (int)a.size();
    while (n > 1) {
        int next_n = 0;
        for (int i = 0; i + 1 < n; i += 2) {
            a[next_n++] = a[i] + a[i + 1];
        }
        if (n % 2 == 1) {
            a[next_n++] = a[n - 1];
        }
        n = next_n;
    }
    return a.empty() ? 0.0 : a[0];
}

// ------------------------
// 生成固定测试数据
// ------------------------
vector<double> generate_data(int n) {
    vector<double> a(n);
    for (int i = 0; i < n; ++i) {
        a[i] = (i % 100) * 0.5 + 1.0;
    }
    return a;
}

// ------------------------
// 浮点比较
// ------------------------
bool almost_equal(double x, double y, double eps = 1e-9) {
    return fabs(x - y) < eps;
}

// ------------------------
// 正确性测试
// ------------------------
void correctness_test() {
    vector<double> a = {1, 2, 3, 4, 5, 6};

    double r1 = sum_naive(a);
    double r2 = sum_two_chain(a);
    double r3 = sum_four_chain_unroll4(a);
    double r4 = sum_tree_inplace(a);

    cout << "===== Correctness Test =====" << endl;
    cout << "Expected: 21" << endl;
    cout << "Naive:        " << r1 << endl;
    cout << "TwoChain:     " << r2 << endl;
    cout << "FourChainU4:  " << r3 << endl;
    cout << "TreeInplace:  " << r4 << endl;

    bool ok = almost_equal(r1, r2) &&
              almost_equal(r1, r3) &&
              almost_equal(r1, r4);

    cout << "Check: " << (ok ? "PASS" : "FAIL") << endl;
    cout << endl;
}

// ------------------------
// 单个算法计时
// ------------------------
volatile double sink;  // 全局或函数外

template <typename Func>
long long benchmark_one(Func f, const vector<double>& a, int repeat, double& result) {
    auto start = high_resolution_clock::now();
    for (int i = 0; i < repeat; ++i) {
        result = f(a);
        sink = result;  // 防止优化
    }
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}
// ------------------------
// 性能测试
// ------------------------
void benchmark_sum() {
    cout << "===== Benchmark: Sum =====" << endl;
    cout << left
         << setw(12) << "n"
         << setw(12) << "repeat"
         << setw(15) << "naive(us)"
         << setw(15) << "twochain(us)"
         << setw(15) << "fourU4(us)"
         << setw(15) << "tree(us)"
         << setw(15) << "2chain_spd"
         << setw(15) << "4U4_spd"
         << setw(15) << "tree_spd"
         << endl;

    vector<int> sizes = {1000, 10000, 50000, 100000, 500000, 1000000, 2000000};

    for (int n : sizes) {
        vector<double> a = generate_data(n);

        int repeat = 1;
        if (n <= 10000) repeat = 5000;
        else if (n <= 100000) repeat = 1000;
        else if (n <= 500000) repeat = 200;
        else repeat = 50;

        double r1 = 0.0, r2 = 0.0, r3 = 0.0, r4 = 0.0;

        long long t1 = benchmark_one(sum_naive, a, repeat, r1);
        long long t2 = benchmark_one(sum_two_chain, a, repeat, r2);
        long long t3 = benchmark_one(sum_four_chain_unroll4, a, repeat, r3);
        long long t4 = benchmark_one(sum_tree_inplace, a, repeat, r4);

        bool ok = almost_equal(r1, r2) &&
                  almost_equal(r1, r3) &&
                  almost_equal(r1, r4);

        if (!ok) {
            cout << "Result mismatch at n = " << n << endl;
            return;
        }

        double spd2 = (t2 == 0) ? 0.0 : (double)t1 / (double)t2;
        double spd3 = (t3 == 0) ? 0.0 : (double)t1 / (double)t3;
        double spd4 = (t4 == 0) ? 0.0 : (double)t1 / (double)t4;

        cout << left
             << setw(12) << n
             << setw(12) << repeat
             << setw(15) << t1
             << setw(15) << t2
             << setw(15) << t3
             << setw(15) << t4
             << setw(15) << fixed << setprecision(2) << spd2
             << setw(15) << fixed << setprecision(2) << spd3
             << setw(15) << fixed << setprecision(2) << spd4
             << endl;
    }

    cout << endl;
}

int main() {
    correctness_test();
    benchmark_sum();
    return 0;
}