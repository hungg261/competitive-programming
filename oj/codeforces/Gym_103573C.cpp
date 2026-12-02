/******************************************************************************
Link: https://codeforces.com/gym/103573/problem/C
Code: Gym_103573C
Time (YYYY-MM-DD-hh.mm.ss): 2026-12-02-15.54.46
*******************************************************************************/
#include<bits/stdc++.h>
using namespace std;

#define int long long

const int MAXN = 3e5, MAXM = 3e5;
int n, m;

struct EdgeTo{
    int v, w, rev;
    bool del = false;
};
vector<EdgeTo> adj[MAXN + 5];
int deg[MAXN + 5];

vector<pair<int, int>> edges;
int ptr[MAXN + 5];

void dfs(int u = 0){
    for(int &it = ptr[u]; it < (int)adj[u].size(); ++it){
        EdgeTo &e = adj[u][it];
        if(e.del) continue;

        e.del = true;
        adj[e.v][e.rev].del = true;

        edges.push_back({u, e.v});
        dfs(e.v);
    }
}

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);

    cin >> n >> m;
    for(int i = 1; i <= m; ++i){
        int a, b;
        cin >> a >> b;

        adj[a].push_back({b, 1, (int)adj[b].size()});
        adj[b].push_back({a, 1, (int)adj[a].size() - 1});

        ++deg[a];
        ++deg[b];
    }

    for(int i = 1; i <= n; ++i){
        if(deg[i] & 1){
            adj[0].push_back({i, 0, (int)adj[i].size()});
            adj[i].push_back({0, 0, (int)adj[0].size() - 1});
        }
    }

    int ans = 0;
    for(int u = 1; u <= n; ++u){
        dfs(u);
        ans += (deg[u] / 2) * (deg[u] - deg[u] / 2);
    }

    cout << ans << "\n";
    for(const pair<int, int> &e: edges){
        int u, v; tie(u, v) = e;
        if(u && v) cout << u << " " << v << "\n";
    }


    return 0;
}
