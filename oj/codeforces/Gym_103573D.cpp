/******************************************************************************
Link: https://codeforces.com/gym/103573/problem/D
Code: Gym_103573D
Time (YYYY-MM-DD-hh.mm.ss): 2026-12-02-17.42.44
*******************************************************************************/
#include<bits/stdc++.h>
using namespace std;

struct Point{
    int a, b, id;

    bool operator < (const Point &other) const {
        return b >= 0 ? a < other.a : a + b > other.a + other.b;
    }
};

const int MAXVAL = 3e4, OFFSET = 1e4 + 5;
int dp[MAXVAL + 5];
Point pre[MAXVAL + 5];

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);

    int n, s;
    cin >> n >> s;

    s += OFFSET;

    vector<Point> U, V;
    for(int i = 1; i <= n; ++i){
        int a, b;
        cin >> a >> b;

        a += OFFSET;

        if(b >= 0) U.push_back({a, b, i});
        else V.push_back({a, b, i});
    }

    sort(begin(U), end(U));
    sort(begin(V), end(V));

    dp[s] = true;

    for(const Point &p: U){
        int a, b; a = p.a; b = p.b;
        for(int v = MAXVAL; v - b >= a; --v){
            if(!dp[v] && dp[v - b]){
                dp[v] = true;
                pre[v] = p;
            }
        }
    }

    for(const Point &p: V){
        int a, b; a = p.a; b = p.b;
        for(int v = max(0, a + b); v - b <= MAXVAL; ++v){
            if(!dp[v] && dp[v - b]){
                dp[v] = true;
                pre[v] = p;
            }
        }
    }

    int ans = s;
    for(int v = 0; v <= MAXVAL; ++v){
        if(dp[v]){
            ans = v;
            break;
        }
    }

    cout << ans - OFFSET << " ";

    vector<int> trace;
    for(int v = ans; v != s; v -= pre[v].b){
        trace.push_back(pre[v].id);
    }
    reverse(begin(trace), end(trace));

    cout << (int)trace.size() << "\n";
    for(int id: trace) cout << id << " ";
    cout << "\n";

    return 0;
}
