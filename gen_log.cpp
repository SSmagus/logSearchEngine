#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long TARGET_SIZE_MB = 200;
    const long long BYTES = TARGET_SIZE_MB * 1024LL * 1024LL;

    ofstream out("large.log", ios::binary);
    if (!out.is_open()) {
        cout << "Failed to create file\n";
        return 0;
    }

    string info  = "INFO service running normally\n";
    string error = "ERROR something went wrong in module X\n";

    long long written = 0;
    int cnt = 0;

    while (written < BYTES) {
        if (cnt % 10 == 0) {
            out << error;
            written += error.size();
        } else {
            out << info;
            written += info.size();
        }
        cnt++;
    }

    out.close();
    cout << "Generated large.log (" << TARGET_SIZE_MB << " MB)\n";
}
