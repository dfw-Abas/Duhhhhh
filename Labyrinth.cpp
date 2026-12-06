#include <iostream>
#include <queue>
#include <string>

using namespace std;

int rows, cols;
char grid[1005][1005];
bool visited[1005][1005];
char came_from[1005][1005];

int main() {
    cin >> rows >> cols;

    int start_r, start_c, end_r, end_c;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            cin >> grid[r][c];
            if (grid[r][c] == 'A') {
                start_r = r;
                start_c = c;
            }
            if (grid[r][c] == 'B') {
                end_r = r;
                end_c = c;
            }
        }
    }

    queue<int> row_q;
    queue<int> col_q;

    row_q.push(start_r);
    col_q.push(start_c);
    visited[start_r][start_c] = true;

    while (!row_q.empty()) {
        int r = row_q.front();
        int c = col_q.front();
        row_q.pop();
        col_q.pop();

        if (r == end_r && c == end_c) break;

        if (r - 1 >= 0 && grid[r - 1][c] != '#' && !visited[r - 1][c]) {
            visited[r - 1][c] = true;
            came_from[r - 1][c] = 'U';
            row_q.push(r - 1);
            col_q.push(c);
        }

        if (r + 1 < rows && grid[r + 1][c] != '#' && !visited[r + 1][c]) {
            visited[r + 1][c] = true;
            came_from[r + 1][c] = 'D';
            row_q.push(r + 1);
            col_q.push(c);
        }

        if (c - 1 >= 0 && grid[r][c - 1] != '#' && !visited[r][c - 1]) {
            visited[r][c - 1] = true;
            came_from[r][c - 1] = 'L';
            row_q.push(r);
            col_q.push(c - 1);
        }

        if (c + 1 < cols && grid[r][c + 1] != '#' && !visited[r][c + 1]) {
            visited[r][c + 1] = true;
            came_from[r][c + 1] = 'R';
            row_q.push(r);
            col_q.push(c + 1);
        }
    }

    if (!visited[end_r][end_c]) {
        cout << "NO\n";
        return 0;
    }

    string backward_path = "";
    int r = end_r;
    int c = end_c;

    while (r != start_r || c != start_c) {
        char step = came_from[r][c];
        backward_path += step;

        if (step == 'U') r++;
        else if (step == 'D') r--;
        else if (step == 'L') c++;
        else if (step == 'R') c--;
    }

    cout << "YES\n";
    cout << backward_path.size() << "\n";

    for (int i = backward_path.size() - 1; i >= 0; i--) {
        cout << backward_path[i];
    }
    cout << "\n";

    return 0;
}
