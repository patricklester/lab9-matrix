#include <bits/stdc++.h>
using namespace std;

using Matrix = vector<vector<long long>>;

bool loadMatricesFromFile(const string& path, Matrix& A, Matrix& B) {
    ifstream fin(path);
    if (!fin) {
        cerr << "Error: cannot open file '" << path << "'\n";
        return false;
    }
    long long N;
    if (!(fin >> N) || N <= 0) {
        cerr << "Error: invalid or missing N\n";
        return false;
    }
    A.assign(N, vector<long long>(N));
    B.assign(N, vector<long long>(N));

    for (long long i = 0; i < N; ++i)
        for (long long j = 0; j < N; ++j)
            if (!(fin >> A[i][j])) { cerr << "Error: not enough entries for matrix A\n"; return false; }

    for (long long i = 0; i < N; ++i)
        for (long long j = 0; j < N; ++j)
            if (!(fin >> B[i][j])) { cerr << "Error: not enough entries for matrix B\n"; return false; }

    return true;
}

void printMatrix(const Matrix& M, const string& title = "Matrix") {
    cout << title << " (" << M.size() << "x" << (M.empty()?0:M[0].size()) << "):\n";
    // auto width based on max abs value
    long long w = 1;
    for (auto& r : M) for (auto x : r) {
        long long len = (x==0?1:(long long)to_string(llabs(x)).size());
        if (x < 0) len++;           // space for minus
        w = max(w, len);
    }
    w = max(3LL, w + 1);            // a little padding
    for (auto& row : M) {
        for (auto x : row) cout << setw((int)w) << x;
        cout << '\n';
    }
}

Matrix add(const Matrix& A, const Matrix& B) {
    size_t n = A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix mul(const Matrix& A, const Matrix& B) {
    size_t n = A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (size_t i = 0; i < n; ++i)
        for (size_t k = 0; k < n; ++k) {
            long long aik = A[i][k];
            for (size_t j = 0; j < n; ++j)
                C[i][j] += aik * B[k][j];
        }
    return C;
}

pair<long long,long long> diagonalSums(const Matrix& M) {
    size_t n = M.size();
    long long mainSum = 0, secondarySum = 0;
    for (size_t i = 0; i < n; ++i) {
        mainSum      += M[i][i];
        secondarySum += M[i][n-1-i];
    }
    return {mainSum, secondarySum};
}

bool inBounds(const Matrix& M, long long r, long long c) {
    long long n = (long long)M.size();
    return r >= 0 && c >= 0 && r < n && c < n;
}

bool swapRows(Matrix& M, long long r1, long long r2) {
    long long n = (long long)M.size();
    if (r1 < 0 || r2 < 0 || r1 >= n || r2 >= n) return false;
    if (r1 == r2) return true;
    swap(M[r1], M[r2]);
    return true;
}

bool swapCols(Matrix& M, long long c1, long long c2) {
    long long n = (long long)M.size();
    if (c1 < 0 || c2 < 0 || c1 >= n || c2 >= n) return false;
    if (c1 == c2) return true;
    for (long long i = 0; i < n; ++i) swap(M[i][c1], M[i][c2]);
    return true;
}

bool updateAt(Matrix& M, long long r, long long c, long long val) {
    if (!inBounds(M, r, c)) return false;
    M[r][c] = val;
    return true;
}

void printMenu() {
    cout << "\n=== Matrix Lab 9 Menu ===\n"
         << "1) Print A and B\n"
         << "2) A + B\n"
         << "3) A * B\n"
         << "4) Diagonal sums of A\n"
         << "5) Diagonal sums of B\n"
         << "6) Swap rows in A (r1 r2)\n"
         << "7) Swap cols in A (c1 c2)\n"
         << "8) Update A at (r,c)=val\n"
         << "9) Swap rows in B (r1 r2)\n"
         << "10) Swap cols in B (c1 c2)\n"
         << "11) Update B at (r,c)=val\n"
         << "0) Exit\n"
         << "Choose: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter input file path: " << flush;
    string path;
    getline(cin, path);
    if (path.empty()) {
        // if newline left in buffer from previous run, try again:
        if (!getline(cin, path)) path = "";
    }

    Matrix A, B;
    if (!loadMatricesFromFile(path, A, B)) return 1;

    cout << "\nLoaded matrices:\n";
    printMatrix(A, "A");
    printMatrix(B, "B");

    while (true) {
        printMenu();
        int op; 
        if (!(cin >> op)) break;

        if (op == 0) break;

        switch (op) {
            case 1: {
                printMatrix(A, "A");
                printMatrix(B, "B");
                break;
            }
            case 2: {
                Matrix C = add(A, B);
                printMatrix(C, "A + B");
                break;
            }
            case 3: {
                Matrix C = mul(A, B);
                printMatrix(C, "A * B");
                break;
            }
            case 4: {
                auto [m, s] = diagonalSums(A);
                cout << "A main diagonal sum = " << m << ", secondary diagonal sum = " << s << "\n";
                break;
            }
            case 5: {
                auto [m, s] = diagonalSums(B);
                cout << "B main diagonal sum = " << m << ", secondary diagonal sum = " << s << "\n";
                break;
            }
            case 6: {
                long long r1, r2; cin >> r1 >> r2;
                if (swapRows(A, r1, r2)) printMatrix(A, "A (after row swap)");
                else cout << "Invalid row indices.\n";
                break;
            }
            case 7: {
                long long c1, c2; cin >> c1 >> c2;
                if (swapCols(A, c1, c2)) printMatrix(A, "A (after col swap)");
                else cout << "Invalid column indices.\n";
                break;
            }
            case 8: {
                long long r, c, v; cin >> r >> c >> v;
                if (updateAt(A, r, c, v)) printMatrix(A, "A (after update)");
                else cout << "Invalid position.\n";
                break;
            }
            case 9: {
                long long r1, r2; cin >> r1 >> r2;
                if (swapRows(B, r1, r2)) printMatrix(B, "B (after row swap)");
                else cout << "Invalid row indices.\n";
                break;
            }
            case 10: {
                long long c1, c2; cin >> c1 >> c2;
                if (swapCols(B, c1, c2)) printMatrix(B, "B (after col swap)");
                else cout << "Invalid column indices.\n";
                break;
            }
            case 11: {
                long long r, c, v; cin >> r >> c >> v;
                if (updateAt(B, r, c, v)) printMatrix(B, "B (after update)");
                else cout << "Invalid position.\n";
                break;
            }
            default:
                cout << "Unknown option.\n";
        }
    }
    return 0;
}
