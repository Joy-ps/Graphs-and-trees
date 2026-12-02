#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> x(n), y(n), p(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> p[i];
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            long long dx = x[i] - x[j], dy = y[i] - y[j];
            if (dx * dx + dy * dy <= p[i] * p[i]) adj[i].push_back(j);
        }
    }
    int best = 0;
    for (int start = 0; start < n; start++) {
        vector<bool> visited(n, false);
        queue<int> q;
        q.push(start);
        visited[start] = true;
        int count = 1;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            for (int next_cow : adj[curr]) {
                if (!visited[next_cow]) {
                    visited[next_cow] = true;
                    q.push(next_cow);
                    count++;
                }
            }
        }
        best = max(best, count);
    }
    cout << best << endl;
    return 0;
}