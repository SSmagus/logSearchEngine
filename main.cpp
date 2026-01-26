#include <bits/stdc++.h>
#include <thread>
using namespace std;

struct Match {
    long long byteOffset;
    string line;
};

class LogSearchEngine {
    string filePath;
    string pattern;
    int numThreads;

    long long fileSize;
    long long chunkSize;

    vector<vector<Match>> threadResults;

    long long getFileSize() {
        ifstream file(filePath, ios::binary | ios::ate);
        if (!file.is_open()) return 0;
        return file.tellg();
    }

    void splitWork() {
        chunkSize = (fileSize + numThreads - 1) / numThreads;
    }

    void scanRange(
        long long start,
        long long end,
        long long logicalStart,
        long long logicalEnd,
        vector<Match>& out
    ) {
        ifstream file(filePath, ios::binary);
        if (!file.is_open()) return;

        file.seekg(start);

        if (start != 0) {
            string dummy;
            getline(file, dummy);
        }

        while (true) {
            long long lineStart = file.tellg();
            if (lineStart == -1 || lineStart >= end) break;

            string line;
            if (!getline(file, line)) break;

            if (lineStart >= logicalStart && lineStart < logicalEnd) {
                if (line.find(pattern) != string::npos) {
                    out.push_back({lineStart, line});
                }
            }
        }
    }

public:
    LogSearchEngine(const string& path, const string& pat, int threads) {
        filePath = path;
        pattern = pat;
        numThreads = threads;
        fileSize = 0;
        chunkSize = 0;
    }

    vector<Match> search() {
        fileSize = getFileSize();
        splitWork();

        threadResults.assign(numThreads, {});

        vector<thread> workers;

        for (int i = 0; i < numThreads; i++) {
            long long logicalStart = i * chunkSize;
            long long logicalEnd   = min((i + 1) * chunkSize, fileSize);

            long long start = (i == 0 ? logicalStart : logicalStart - 1);
            long long end   = min(logicalEnd + 1, fileSize);

            workers.emplace_back(
                &LogSearchEngine::scanRange,
                this,
                start,
                end,
                logicalStart,
                logicalEnd,
                ref(threadResults[i])
            );
        }

        for (auto& t : workers) t.join();

        vector<Match> res;
        for (auto& v : threadResults)
            res.insert(res.end(), v.begin(), v.end());

        return res;
    }
};

int main() {
    string file = "large.log";
    string pattern = "ERROR";
    vector<int> threadCounts = {1, 2, 4, 8};

    for (int t : threadCounts) {
        LogSearchEngine engine(file, pattern, t);

        auto start = chrono::high_resolution_clock::now();
        auto res = engine.search();
        auto end = chrono::high_resolution_clock::now();

        auto ms = chrono::duration_cast<chrono::milliseconds>(end - start).count();

        cout << "Threads: " << t
             << " | Matches: " << res.size()
             << " | Time: " << ms << " ms\n";
    }

    return 0;
}
