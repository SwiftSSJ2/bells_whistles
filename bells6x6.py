import time

def parse_hint_line(line):
    """Convertit une ligne d'entrée en liste d'entiers.
       Accepte '2 2' ou '22' indifféremment."""
    if ' ' in line:
        return [int(x) for x in line.split() if x.isdigit()]
    else:
        return [int(ch) for ch in line if ch.isdigit()]

def is_valid_line(line, hints, symbol):
    blocks = []
    count = 0
    for cell in line:
        if cell == symbol:
            count += 1
        else:
            if count > 0:
                blocks.append(count)
                count = 0
    if count > 0:
        blocks.append(count)
    if len(blocks) > len(hints):
        return False
    for i in range(len(blocks)):
        if blocks[i] > hints[i]:
            return False
    return True

def check_full_grid():
    for r in range(N):
        line = grid[r]
        blocks = []
        count = 0
        for cell in line:
            if cell == 'X':
                count += 1
            else:
                if count > 0:
                    blocks.append(count)
                    count = 0
        if count > 0:
            blocks.append(count)
        if blocks != row_hints[r]:
            return False

    for c in range(N):
        line = [grid[r][c] for r in range(N)]
        blocks = []
        count = 0
        for cell in line:
            if cell == 'O':
                count += 1
            else:
                if count > 0:
                    blocks.append(count)
                    count = 0
        if count > 0:
            blocks.append(count)
        if blocks != col_hints[c]:
            return False
    return True

def solve(pos=0):
    if pos == N * N:
        return check_full_grid()
    r, c = divmod(pos, N)
    for sym in ['X', 'O']:
        grid[r][c] = sym
        if is_valid_line(grid[r], row_hints[r], 'X') and \
           is_valid_line([grid[i][c] for i in range(N)], col_hints[c], 'O'):
            if solve(pos + 1):
                return True
    grid[r][c] = ''
    return False

# --- Programme principal ---
print("=== Résolveur X/O ===")
N = int(input("Taille de la grille : "))

print("\n--- Indices des lignes ---")
row_hints = []
for i in range(N):
    line = input(f"Ligne {i+1} : ")
    row_hints.append(parse_hint_line(line))

print("\n--- Indices des colonnes ---")
col_hints = []
for i in range(N):
    line = input(f"Colonne {i+1} : ")
    col_hints.append(parse_hint_line(line))

grid = [['' for _ in range(N)] for _ in range(N)]

start = time.time()
if solve():
    print(f"\n✅ Solution trouvée en {time.time() - start:.3f} secondes :\n")
    for row in grid:
        print(' '.join(row))
else:
    print("\n❌ Aucune solution trouvée.")