#include <iostream>
#include <vector>
#include <chrono>
#include <sstream>
using namespace std;

int N;
vector<vector<int>> row_hints;
vector<vector<int>> col_hints;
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

// Résolution récursive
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

// Lecture d'une ligne d'indices
vector<int> parse_hint_line(const string &line) {
    vector<int> result;
    if (line.find(' ') != string::npos) {
        stringstream ss(line);
        int num;
        while (ss >> num)
            result.push_back(num);
    } else {
        for (char ch : line)
            if (isdigit(ch))
                result.push_back(ch - '0');
    }
    return result;
}

// --- Affichage graphique dans la console ---
void afficherGrilleGraphique() {
    cout << "\n";
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            char sym = grid[r][c];
            if (sym == 'X')
                cout << "🟥 "; // Rouge pour X
            else if (sym == 'O')
                cout << "🟪 "; // Violet pour O
            else
                cout << "⬛ "; // Vide
        }
        cout << "\n";
    }
    cout << "\n";
}

int main() {
    cout << "Entrez la taille de la grille (N) : ";
    cin >> N;
    cin.ignore();

    row_hints.resize(N);
    col_hints.resize(N);

    cout << "\n--- Indices des lignes ---\n";
    for (int i = 0; i < N; ++i) {
        cout << "Ligne " << i + 1 << " : ";
        string input;
        getline(cin, input);
        row_hints[i] = parse_hint_line(input);
    }

    cout << "\n--- Indices des colonnes ---\n";
    for (int i = 0; i < N; ++i) {
        cout << "Colonne " << i + 1 << " : ";
        string input;
        getline(cin, input);
        col_hints[i] = parse_hint_line(input);
    }

    grid = vector<vector<char>>(N, vector<char>(N));
    possible_rows = vector<vector<vector<char>>>(N);

    for (int r = 0; r < N; ++r) {
        vector<char> line(N, 'O');
        generate_lines(r, row_hints[r], line, 0, 0);
    }

    auto start = chrono::high_resolution_clock::now();
    if (solve()) {
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> diff = end - start;
        cout << "\n✅ Solution trouvée en " << diff.count() << " secondes !\n";
        afficherGrilleGraphique();
    } else {
        cout << "\n❌ Aucune solution trouvée.\n";
    }

    return 0;
}