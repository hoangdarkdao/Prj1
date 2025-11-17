#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge { int to; ll cap; int rev; };
int main(){
    freopen("input.txt", "r", stdin);
    
    int n, m;
    cin >> n >> m;
    vector<vector<Edge>> g(n+1);
    auto add_edge = [&](int u, int v, ll c){
        g[u].push_back({v, c, (int)g[v].size()});
        g[v].push_back({u, 0, (int)g[u].size()-1});
    };
    for(int i=0;i<m;i++){
        int u,v; ll c;
        cin >> u >> v >> c;
        add_edge(u,v,c);
    }
    int s = 1, t = n;
    ll maxflow = 0;
    auto t0 = chrono::high_resolution_clock::now();
    
    while(true){
        vector<pair<int,int>> parent(n+1, {-1,-1});
        queue<int> q;
        q.push(s);
        parent[s] = {s,-1};
        while(!q.empty() && parent[t].first == -1){
            int u = q.front(); q.pop();
            for(int i=0;i<(int)g[u].size();++i){
                Edge &e = g[u][i];
                if(parent[e.to].first == -1 && e.cap > 0){
                    parent[e.to] = {u, i};
                    q.push(e.to);
                    if(e.to == t) break;
                }
            }
        }
        if(parent[t].first == -1) break;
        ll aug = LLONG_MAX;
        int v = t;
        while(v != s){
            auto p = parent[v];
            Edge &e = g[p.first][p.second];
            aug = min(aug, e.cap);
            v = p.first;
        }
        v = t;
        while(v != s){
            auto p = parent[v];
            Edge &e = g[p.first][p.second];
            Edge &rev = g[v][e.rev];
            e.cap -= aug;
            rev.cap += aug;
            v = p.first;
        }
        maxflow += aug;
    }
    auto t1 = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(t1 - t0).count();
    cout << "Max flow: " << maxflow << "\n";
    cout << "Time (ms): " << fixed << setprecision(3) << ms << "\n";
    return 0;
}
