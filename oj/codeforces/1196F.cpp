/******************************************************************************
Link: https://codeforces.com/problemset/problem/1196/F
Code: 1196F
Time (YYYY-MM-DD-hh.mm.ss): 2026-11-29-16.36.03
*******************************************************************************/
#include<bits/stdc++.h>
using namespace std;

#define int long long

struct Edge{
    int u, v, w;

    bool operator < (const Edge &other) const {
        return w < other.w;
    }
};

const int INF = 1e18;
int n, m, k;
vector<Edge> edges;

void solve(){
    vector<int> nodes;

    for(int i = 0; i < min(m, k); ++i){
        nodes.push_back(edges[i].u);
        nodes.push_back(edges[i].v);
    }

    sort(begin(nodes), end(nodes));
    nodes.erase(unique(begin(nodes), end(nodes)), end(nodes));

    auto g = [&](int x){ return lower_bound(begin(nodes), end(nodes), x) - begin(nodes); };

    int sz = nodes.size();

    vector<vector<int>> f(sz, vector<int>(sz, INF));
    for(int i = 0; i < min(m, k); ++i){
        int u = g(edges[i].u),
            v = g(edges[i].v);

        f[u][v] = f[v][u] = edges[i].w;
    }

    for(int o = 0; o < sz; ++o){
        for(int i = 0; i < sz; ++i){
            for(int j = 0; j < sz; ++j){
                f[i][j] = min(f[i][j], f[i][o] + f[o][j]);
            }
        }
    }

    vector<int> values;
    for(int i = 0; i < sz; ++i){
        for(int j = i + 1; j < sz; ++j){
            values.push_back(f[i][j]);
        }
    }
    sort(begin(values), end(values));

    cout << values[k - 1] << "\n";
}

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);

    cin >> n >> m >> k;
    for(int i = 1; i <= m; ++i){
        int u, v, w;
        cin >> u >> v >> w;

        edges.push_back({u, v, w});
    }

    sort(begin(edges), end(edges));

    solve();

    return 0;
}
