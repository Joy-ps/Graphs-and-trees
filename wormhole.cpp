#include <bits/stdc++.h>
using namespace std;
struct Wormhole {
    int u, v, w;
};
int n, m;
int p[100005];                
vector<Wormhole> wormholes;
vector<int> adj[100005];      
int comp[100005];             
bool can_sort(int min_width) {
    for (int i = 1; i <= n; i++) {
        adj[i].clear();
        comp[i] = 0;
    }
    for (int i = 0; i < m; i++) {
        if (wormholes[i].w >= min_width) {
            adj[wormholes[i].u].push_back(wormholes[i].v);
            adj[wormholes[i].v].push_back(wormholes[i].u);
        }
    }
    int comp_id = 0;
    for (int i = 1; i <= n; i++) {
        if (comp[i] == 0) {
            comp_id++;
            queue<int> q;
            q.push(i);
            comp[i] = comp_id;
            while (!q.empty()) {
                int curr = q.front();
                q.pop();
                for (int neighbor : adj[curr]) {
                    if (comp[neighbor] == 0) {
                        comp[neighbor] = comp_id;
                        q.push(neighbor);
                    }
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (comp[p[i]] != comp[i]) {
            return false;
        }
    }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    bool already_sorted = true;
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        if (p[i] != i) {
            already_sorted = false;
        }
    }
    if (already_sorted) {
        cout << -1 << "\n";
        return 0;
    }
    int max_w = 0;
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        wormholes.push_back({a, b, w});
        max_w = max(max_w, w);
    }
    int low = 1, high = max_w;
    int ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (can_sort(mid)) {
            ans = mid;       
            low = mid + 1;
        } else {
            high = mid - 1;  
        }
    }
    cout << ans << "\n";
    return 0;
}