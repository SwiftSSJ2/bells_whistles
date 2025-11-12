import time

N = 6
row_hints = [[2,2], [2,2], [1,3], [3], [2,2], [1,1,1]]
col_hints = [[1], [1,1], [2,1], [2,2], [1], [2,1]]

grid = [['' for _ in range(N)] for _ in range(N)]

# Vérifie si une ligne/colonne partielle peut encore être valide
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

    # Trop de blocs ? impossible
    if len(blocks) > len(hints):
        return False
    # Un bloc dépasse sa taille ?
    for i in range(len(blocks)):
        if blocks[i] > hints[i]:
            return False
    return True

# Vérifie toute la grille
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

# Backtracking case par case
def solve(pos=0):
    if pos == N*N:
        return check_full_grid()
    
    r, c = divmod(pos, N)
    for sym in ['X','O']:
        grid[r][c] = sym
        # Vérification ligne/colonne partielle
        if is_valid_line(grid[r], row_hints[r], 'X') and is_valid_line([grid[i][c] for i in range(N)], col_hints[c], 'O'):
            if solve(pos+1):
                return True
    grid[r][c] = ''
    return False

# --- Exécution ---
start = time.time()
if solve():
    print(f"✅ Solution trouvée en {time.time() - start:.3f} secondes :")
    for row in grid:
        print(' '.join(row))
else:
    print("❌ Aucune solution trouvée.")
