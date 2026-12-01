#include <bits/stdc++.h>
using namespace std;
struct Point {
    int r;
    int c;
};
int n, m;
char grid[1005][1005];        
bool visited[1005][1005];     
char moves[1005][1005]; 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    Point start, finish;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            cin >> grid[r][c];
            if (grid[r][c] == 'A') {
                start = {r, c};
            }
            if (grid[r][c] == 'B') {
                finish = {r, c};
            }
        }
    }
    queue<Point> q;
    q.push(start);
    visited[start.r][start.c] = true;
    bool reached_B = false;
    while (!q.empty()) {
        Point current = q.front();
        q.pop();
        int r = current.r;
        int c = current.c;
        if (r == finish.r && c == finish.c) {
            reached_B = true;
            break;
        }
        if (r - 1 >= 0 && grid[r - 1][c] != '#' && !visited[r - 1][c]) {
            visited[r - 1][c] = true;
            moves[r - 1][c] = 'U';
            q.push({r - 1, c});
        }
        if (r + 1 < n && grid[r + 1][c] != '#' && !visited[r + 1][c]) {
            visited[r + 1][c] = true;
            moves[r + 1][c] = 'D';
            q.push({r + 1, c});
        }
        if (c - 1 >= 0 && grid[r][c - 1] != '#' && !visited[r][c - 1]) {
            visited[r][c - 1] = true;
            moves[r][c - 1] = 'L';
            q.push({r, c - 1});
        }
        if (c + 1 < m && grid[r][c + 1] != '#' && !visited[r][c + 1]) {
            visited[r][c + 1] = true;
            moves[r][c + 1] = 'R';
            q.push({r, c + 1});
        }
    }
    if (!reached_B) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
        string path = "";
        int r = finish.r;
        int c = finish.c;
        while (r != start.r || c != start.c) {
            char step = moves[r][c];
            path += step;
            if (step == 'U') r++;
            else if (step == 'D') r--;
            else if (step == 'L') c++;
            else if (step == 'R') c--;
        }
        reverse(path.begin(), path.end());
        cout << path.length() << "\n";
        cout << path << "\n";
    }
    return 0;
}