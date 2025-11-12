#include <iostream>
#include <vector>
#include <chrono>
using namespace std;

int N = 9;
vector<vector<int>> row_hints = {
    {2,2,2}, {1,1}, {1,1,1}, {1,1,2,1}, {2,1,1,1}, {1,2,1}, {1,1,2}, {1,1,1,1}, {1,1,2,1}
};
vector<vector<int>> col_hints = {
    {2,1}, {2,1,2}, {2,3}, {1,2,2}, {2,2}, {2,3}, {4,1,2}, {1,2,2}, {2,2}
};

vector<vector<char>> grid;
vector<vector<vector<char>>> possible_rows;

// Génère toutes les lignes valides pour un indice
void generate_lines(int idx, const vector<int> &hints, vector<char> &line, int pos, int h) {
    if (h == hints.size()) {
        for (int i = pos; i < N; ++i) line[i] = 'O';
        possible_rows[idx].push_back(line);
        return;
    }

    int block = hints[h];
    for (int gap = 0; pos + gap + block <= N; ++gap) {
        vector<char> new_line = line;
        for (int i = 0; i < gap; ++i) new_line[pos + i] = 'O';
        for (int i = 0; i < block; ++i) new_line[pos + gap + i] = 'X';
        int next_pos = pos + gap + block;
        if (h < hints.size() - 1) {
            if (next_pos < N) new_line[next_pos++] = 'O';
            else continue;
        }
        generate_lines(idx, hints, new_line, next_pos, h + 1);
    }
}

// Vérifie les colonnes partielles pour pruning
bool valid_partial(int r) {
    for (int c = 0; c < N; ++c) {
        vector<int> blocks;
        int count = 0;
        for (int i = 0; i <= r; ++i) {
            if (grid[i][c] == 'O') count++;
            else { if (count > 0) { blocks.push_back(count); count = 0; } }
        }
        if (count > 0) blocks.push_back(count);
        if (blocks.size() > col_hints[c].size()) return false;
        for (int i = 0; i < blocks.size(); ++i)
            if (blocks[i] > col_hints[c][i]) return false;
    }
    return true;
}

// Backtracking ligne par ligne
bool solve(int r = 0) {
    if (r == N) {
        for (int c = 0; c < N; ++c) {
            vector<int> blocks;
            int count = 0;
            for (int i = 0; i < N; ++i) {
                if (grid[i][c] == 'O') count++;
                else { if (count > 0) { blocks.push_back(count); count = 0; } }
            }
            if (count > 0) blocks.push_back(count);
            if (blocks != col_hints[c]) return false;
        }
        return true;
    }

    for (auto &line : possible_rows[r]) {
        grid[r] = line;
        if (valid_partial(r) && solve(r + 1)) return true;
    }
    return false;
}

int main() {
    grid = vector<vector<char>>(N, vector<char>(N));
    possible_rows = vector<vector<vector<char>>>(N);

    // Génération rapide de toutes les lignes valides
    for (int r = 0; r < N; ++r) {
        vector<char> line(N, 'O');
        generate_lines(r, row_hints[r], line, 0, 0);
    }

    auto start = chrono::high_resolution_clock::now();
    if (solve()) {
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> diff = end - start;
        cout << "✅ Solution trouvée en " << diff.count() << " secondes\n";
        for (auto &row : grid) {
            for (char c : row) cout << c << " ";
            cout << "\n";
        }
    } else {
        cout << "❌ Aucune solution trouvée\n";
    }
}