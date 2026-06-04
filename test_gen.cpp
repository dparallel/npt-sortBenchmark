#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <climits>

using namespace std;

namespace TestGenerators {
    // === PROBLEM A: INT (N = 10^5) ===
    vector<int> gen_A1(int n) {
        mt19937 rng(42);
        uniform_int_distribution<int> dist(INT_MIN, INT_MAX);
        vector<int> res(n);
        for (int i = 0; i < n; i++) res[i] = dist(rng);
        return res;
    }
    vector<int> gen_A2(int n) { return vector<int>(n, 0); }
    vector<int> gen_A3(int n) {
        vector<int> res(n);
        for (int i = 0; i < n; i++) res[i] = (i % 2 == 0) ? INT_MAX : INT_MIN;
        return res;
    }
    vector<int> gen_A4(int n) {
        mt19937 rng(42); uniform_int_distribution<int> dist(0, 1);
        vector<int> res(n);
        for (int i = 0; i < n; i++) res[i] = dist(rng);
        return res;
    }
    vector<int> gen_A5(int n) {
        vector<int> res(n); int half = n / 2;
        for (int i = 0; i < half; i++) { res[i] = i; res[n - 1 - i] = i; }
        if (n % 2 != 0) res[half] = half;
        return res;
    }

    // === PROBLEM B: STRLEXI (N = 10^5) ===
    vector<string> gen_B1(int n) { return vector<string>(n, string(100, 'a')); }
    vector<string> gen_B2(int n) {
        mt19937 rng(42); uniform_int_distribution<int> dist('a', 'z');
        vector<string> res(n, string(100, 'a'));
        for (int i = 0; i < n; i++) { res[i][99] = dist(rng); res[i][98] = dist(rng); }
        return res;
    }
    vector<string> gen_B3(int n) {
        mt19937 rng(42); uniform_int_distribution<int> dist(0, 1);
        vector<string> res(n, string(100, 'a'));
        for (int i = 0; i < n; i++) res[i][99] = dist(rng) ? 'a' : 'b';
        return res;
    }
    vector<string> gen_B4(int n) {
        mt19937 rng(42); uniform_int_distribution<int> dist('a', 'z');
        vector<string> res(n, string(100, 'a'));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < 100; j++) res[i][j] = dist(rng);
        }
        return res;
    }
    vector<string> gen_B5(int n) {
        vector<string> res(n, string(100, 'a'));
        for (int i = 0; i < n; i++) {
            int val = n - i - 1, pos = 99;
            while (val > 0 && pos >= 0) {
                res[i][pos] = 'a' + (val % 26); val /= 26; pos--;
            }
        }
        return res;
    }

    // === PROBLEM C: STRLENLEXI (N = 10^4) ===
    vector<string> gen_C1(int n) { return vector<string>(n, string(100, 'a')); }
    vector<string> gen_C2(int n) {
        mt19937 rng(42); uniform_int_distribution<int> dist('a', 'z');
        vector<string> res(n, string(100, 'a'));
        for (int i = 0; i < n; i++) {
            for (int j = 95; j < 100; j++) res[i][j] = dist(rng);
        }
        return res;
    }
    vector<string> gen_C3(int n) {
        vector<string> res = gen_B5(n);
        for (int i = 0; i < n / 2; i++) res[i].swap(res[n - i - 1]);
        mt19937 rng(42); uniform_int_distribution<int> dist(0, n - 1);
        int swaps = n / 100;
        for (int i = 0; i < swaps; i++) res[dist(rng)].swap(res[dist(rng)]);
        return res;
    }
    vector<string> gen_C4(int n) {
        vector<string> res(n);
        for (int i = 0; i < n; i++) res[i] = string(10 + (i % 91), 'a');
        mt19937 rng(42);
        for (int i = n - 1; i > 0; i--) {
            uniform_int_distribution<int> dist(0, i);
            res[i].swap(res[dist(rng)]);
        }
        return res;
    }
    vector<string> gen_C5(int n) {
        mt19937 rng(42); uniform_int_distribution<int> dist(0, 1);
        vector<string> res(n, string(100, 'a'));
        for (int i = 0; i < n; i++) res[i][99] = dist(rng) ? 'a' : 'b';
        return res;
    }
}

int main(int argc, char* argv[]) {
    // Toi uu toc do I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <int|strlexi|strlenlexi> <1|2|3|4|5>\n";
        return 1;
    }

    string type = argv[1];
    int test_idx = stoi(argv[2]);

    if (type == "int") {
        int n = 100000;
        vector<int> res;
        switch(test_idx) {
            case 1: res = TestGenerators::gen_A1(n); break;
            case 2: res = TestGenerators::gen_A2(n); break;
            case 3: res = TestGenerators::gen_A3(n); break;
            case 4: res = TestGenerators::gen_A4(n); break;
            case 5: res = TestGenerators::gen_A5(n); break;
            default: return 1;
        }
        cout << n << "\n";
        for (int x : res) cout << x << "\n";

    } else if (type == "strlexi") {
        int n = 100000;
        vector<string> res;
        switch(test_idx) {
            case 1: res = TestGenerators::gen_B1(n); break;
            case 2: res = TestGenerators::gen_B2(n); break;
            case 3: res = TestGenerators::gen_B3(n); break;
            case 4: res = TestGenerators::gen_B4(n); break;
            case 5: res = TestGenerators::gen_B5(n); break;
            default: return 1;
        }
        cout << n << "\n";
        for (const string& s : res) cout << s << "\n";

    } else if (type == "strlenlexi") {
        int n = 10000;
        vector<string> res;
        switch(test_idx) {
            case 1: res = TestGenerators::gen_C1(n); break;
            case 2: res = TestGenerators::gen_C2(n); break;
            case 3: res = TestGenerators::gen_C3(n); break;
            case 4: res = TestGenerators::gen_C4(n); break;
            case 5: res = TestGenerators::gen_C5(n); break;
            default: return 1;
        }
        cout << n << "\n";
        for (const string& s : res) cout << s << "\n";
    } else {
        return 1;
    }

    return 0;
}