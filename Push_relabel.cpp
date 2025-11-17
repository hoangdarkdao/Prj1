#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Edge { int to; int rev; ll cap; };

int main() {
    freopen("input.txt","r",stdin);

    int n,m;
    cin >> n >> m;
    vector<vector<Edge>> g(n+1);

    auto add_edge = [&](int u,int v,ll c){
        g[u].push_back({v,(int)g[v].size(),c});
        g[v].push_back({u,(int)g[u].size()-1,0});
    };

    for(int i=0;i<m;i++){
        int u,v; ll c; cin>>u>>v>>c;
        add_edge(u,v,c);
    }

    int s=1, t=n;
    vector<ll> excess(n+1,0);
    vector<int> height(n+1,0);

    // initialize preflow
    height[s] = n;
    for(auto &e: g[s]){
        if(e.cap>0){
            excess[e.to] += e.cap;
            excess[s] -= e.cap;
            g[e.to][e.rev].cap += e.cap;
            e.cap = 0;
        }
    }

    auto push = [&](int u, Edge &e){
        ll f = min(excess[u], e.cap);
        if(f==0) return;
        e.cap -= f;
        g[e.to][e.rev].cap += f;
        excess[u] -= f;
        excess[e.to] += f;
    };

    auto relabel = [&](int u){
        int nh = INT_MAX;
        for(auto &e: g[u]) if(e.cap>0) nh = min(nh, height[e.to]);
        if(nh<INT_MAX) height[u] = nh + 1;
    };

    auto t0 = chrono::high_resolution_clock::now();

    bool changed = true;
    while(changed){
        changed = false;
        for(int u=1; u<=n; u++){
            if(u==s||u==t) continue;
            while(excess[u]>0){
                bool pushed = false;
                for(auto &e: g[u]){
                    if(e.cap>0 && height[u]==height[e.to]+1){
                        push(u,e);
                        pushed = true;
                        changed = true;
                        break;
                    }
                }
                if(!pushed){
                    relabel(u);
                    changed = true;
                }
            }
        }
    }

    ll maxflow = excess[t];
    auto t1 = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double,milli>(t1-t0).count();

    cout << "Max flow: " << maxflow << "\n";
    cout << "Time (ms): " << fixed << setprecision(3) << ms << "\n";

    return 0;
}
