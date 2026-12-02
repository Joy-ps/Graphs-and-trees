#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, char>>> adj(n + 1);
    vector<vector<bool>> e(n + 1, vector<bool>(n + 1, false));
    for (int i = 0; i < m; i++) {
        int a, b;
        char c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
        e[a][b] = true;
        e[b][a] = true;
    }
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, -1));
    queue<pair<int, int>> q;
    dist[1][n] = 0;
    q.push({1, n});
    int ans = INT_MAX;
    while (!q.empty()) {
        auto [u, v] = q.front();
        q.pop();
        int d = dist[u][v];
        if (u == v) {
            ans = min(ans, 2 * d);
            continue;
        }
        if (e[u][v]) {
            ans = min(ans, 2 * d + 1);
        }
        for (auto [nu, c1] : adj[u]) {
            for (auto [nv, c2] : adj[v]) {
                if (c1 == c2 && dist[nu][nv] == -1) {
                    dist[nu][nv] = d + 1;
                    q.push({nu, nv});
                }
            }
        }
    }
    cout << (ans == INT_MAX ? -1 : ans) << "\n";
    return 0;
}