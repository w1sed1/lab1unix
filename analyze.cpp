#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>
#include <map>

using namespace std;

int main() {
    ifstream file("result.txt");
    vector<long long> sizes;
    string line;

    while (getline(file, line)) {
        try {
            long long size = stoll(line);
            if (size > 0) sizes.push_back(size);
        } catch (...) {}
    }

    if (sizes.empty()) return 1;

    sort(sizes.begin(), sizes.end());

    size_t idx_a = sizes.size() * 0.05;
    size_t idx_b = sizes.size() * 0.90;

    cout << "a: " << sizes[idx_a] << "\n";
    cout << "b: " << sizes[idx_b] << "\n\n";

    map<int, int> hist;
    int max_count = 0;

    for (long long s : sizes) {
        int bin = log10(s);
        hist[bin]++;
        if (hist[bin] > max_count) max_count = hist[bin];
    }

    cout << "Гістограма (Log10 розмір):\n";
    for (auto const& [bin, count] : hist) {
        cout << "10^" << bin << " байт | ";
        int bar_len = max_count > 0 ? (count * 50) / max_count : 0;
        for (int i = 0; i < bar_len; ++i) cout << "*";
        cout << " (" << count << ")\n";
    }

    ofstream csv_hist("histogram.csv");
    csv_hist << "Розмір_Log10,Кількість\n";
    for (auto const& [bin, count] : hist) {
        csv_hist << pow(10, bin) << "," << count << "\n";
    }

    ofstream csv_ecdf("ecdf.csv");
    csv_ecdf << "Розмір,Кумулятивна_Частка\n";
    for (size_t i = 0; i < sizes.size(); i += sizes.size() / 100 + 1) {
        csv_ecdf << sizes[i] << "," << (double)i / sizes.size() << "\n";
    }

    return 0;
}
