#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool dfs(int u, int t, vector<vector<ll>> &cap, vector<vector<int>> &adj,
         vector<int> &parent) {
    parent[u] = u;
    stack<int> st;
    st.push(u);
    while(!st.empty()) {
        int cur = st.top(); st.pop();
        for(int v : adj[cur]) {
            if(parent[v] == -1 && cap[cur][v] > 0) {
                parent[v] = cur;
                if(v == t) return true;
                st.push(v);
            }
        }
    }
    return parent[t] != -1;
}

int main() {
    freopen("input.txt", "r", stdin);

    int n, m;
    cin >> n >> m;

    vector<vector<ll>> cap(n+1, vector<ll>(n+1,0));
    vector<vector<int>> adj(n+1);

    for(int i=0;i<m;i++){
        int u,v; ll c;
        cin >> u >> v >> c;
        if(cap[u][v]==0){
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        cap[u][v] += c;
    }

    int s = 1, t = n;
    ll maxflow = 0;
    auto t0 = chrono::high_resolution_clock::now();

    while(true){
        vector<int> parent(n+1, -1);
        if(!dfs(s, t, cap, adj, parent)) break;

        ll aug = LLONG_MAX;
        int v = t;
        while(v != s){
            int u = parent[v];
            aug = min(aug, cap[u][v]);
            v = u;
        }

        v = t;
        while(v != s){
            int u = parent[v];
            cap[u][v] -= aug;
            cap[v][u] += aug;
            v = u;
        }

        maxflow += aug;
    }

    auto t1 = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(t1 - t0).count();
    cout << "Max flow: " << maxflow << "\n";
    cout << "Time (ms): " << fixed << setprecision(3) << ms << "\n";
    return 0;
}
