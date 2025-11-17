#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge { int to; int rev; ll cap; };
int main(){
    freopen("input.txt", "r", stdin);
    
    int n, m;
    cin >> n >> m;
    vector<vector<Edge>> g(n+1);
    auto add_edge = [&](int u, int v, ll c){
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size()-1, 0});
    };
    for(int i=0;i<m;i++){
        int u,v; ll c;
        cin >> u >> v >> c;
        add_edge(u,v,c);
    }
    int s = 1, t = n;
    vector<ll> excess(n+1,0);
    vector<int> height(n+1,0), cur(n+1,0);
    height[s] = n;
    for(auto &e : g[s]){
        if(e.cap>0){
            ll f = e.cap;
            e.cap -= f;
            g[e.to][e.rev].cap += f;
            excess[e.to] += f;
            excess[s] -= f;
        }
    }
    list<int> nodes;
    for(int i=1;i<=n;i++) if(i!=s && i!=t) nodes.push_back(i);
    auto push = [&](int u, Edge &e){
        ll f = min(excess[u], e.cap);
        if(f<=0) return;
        e.cap -= f;
        g[e.to][e.rev].cap += f;
        excess[u] -= f;
        excess[e.to] += f;
    };
    auto relabel = [&](int u){
        int nh = INT_MAX;
        for(auto &e : g[u]) if(e.cap>0) nh = min(nh, height[e.to]);
        if(nh<INT_MAX) height[u] = nh + 1;
    };
    auto discharge = [&](int u){
        while(excess[u]>0){
            if(cur[u] < (int)g[u].size()){
                Edge &e = g[u][cur[u]];
                if(e.cap>0 && height[u]==height[e.to]+1){
                    push(u, e);
                }else cur[u]++;
            }else{
                relabel(u);
                cur[u]=0;
            }
        }
    };
    auto t0 = chrono::high_resolution_clock::now();
    for(auto it = nodes.begin(); it != nodes.end(); ){
        int u = *it;
        int oldh = height[u];
        discharge(u);
        auto next_it = std::next(it);
        if(height[u] > oldh){
            nodes.splice(nodes.begin(), nodes, it);
            it = nodes.begin();
        }else it = next_it;
    }
    auto t1 = chrono::high_resolution_clock::now();
    ll maxflow = excess[t];
    double ms = chrono::duration<double, milli>(t1 - t0).count();
    cout << "Max flow: " << maxflow << "\n";
    cout << "Time (ms): " << fixed << setprecision(3) << ms << "\n";
    return 0;
}
