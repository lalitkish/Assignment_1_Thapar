#include <iostream>
#include <vector>

using namespace std;

void dfs(vector<vector<char>> &grid, int x, int y) {
    int m = grid.size();
    int n = grid[0].size();

    if (x < 0 || y < 0 || x >= m || y >= n) {
        return;
    }
    if (grid[x][y] != '1') {
        return;
    }

    grid[x][y] = '0'; // mark visited (water)

    dfs(grid, x + 1, y);
    dfs(grid, x - 1, y);
    dfs(grid, x, y + 1);
    dfs(grid, x, y - 1);
}

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<char>> grid(m, vector<char>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    int islands = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '1') {
                islands++;
                dfs(grid, i, j);
            }
        }
    }

    cout << islands << endl;

    return 0;
}
