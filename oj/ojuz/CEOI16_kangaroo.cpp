/******************************************************************************
Link: https://oj.uz/problem/view/CEOI16_kangaroo
Code: CEOI16_kangaroo
Time (YYYY-MM-DD-hh.mm.ss): 2026-11-29-18.27.26
*******************************************************************************/
#include<bits/stdc++.h>
using namespace std;

#define int long long

const int MOD = 1e9 + 7;
const int MAXN = 2000;
int n, cs, cf;

int dp[MAXN + 5][MAXN + 5];

void add(int i, int j, int delta){
    if(i < 0 || j <= 0 || i > n || j > n) return;
    dp[i][j] += delta;
    dp[i][j] %= MOD;
}

void solve(){
    dp[0][0] = 1;
    for(int i = 1; i <= n; ++i){
        for(int j = 0; j <= n; ++j){
            if(i == cs || i == cf){
                add(i, j + 1, dp[i - 1][j]);
                add(i, j, dp[i - 1][j]);
            }
            else{
                int left = j + 1 - (i > cs) - (i > cf);
                add(i, j + 1, dp[i - 1][j] * left);
                add(i, j - 1, dp[i - 1][j] * (j - 1));
            }
        }
    }

    cout << dp[n][1] << "\n";
}

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);

    cin >> n >> cs >> cf;

    solve();

    return 0;
}
