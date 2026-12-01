/******************************************************************************
Link: https://codeforces.com/gym/100766/problem/C
Code: Gym_100766C
Time (YYYY-MM-DD-hh.mm.ss): 2026-12-01-13.13.52
*******************************************************************************/
#include<bits/stdc++.h>
using namespace std;

#define int long long

struct SparseBIT2D {
    int n;
    vector<vector<int>> ys;
    vector<vector<long long>> bit;

    SparseBIT2D(int _n) : n(_n) {
        ys.resize(n + 1);
        bit.resize(n + 1);
    }

    void fake_update(int x, int y) {
        for (int i = x; i <= n; i += i & -i) {
            ys[i].push_back(y);
        }
    }

    void build() {
        for (int i = 1; i <= n; i++) {
            sort(ys[i].begin(), ys[i].end());
            ys[i].erase(unique(ys[i].begin(), ys[i].end()), ys[i].end());
            bit[i].assign(ys[i].size() + 1, 0);
        }
    }

    void update(int x, int y, long long v) {
        for (int i = x; i <= n; i += i & -i) {
            int j = lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin() + 1;
            for (; j < (int)bit[i].size(); j += j & -j) {
                bit[i][j] += v;
            }
        }
    }

    long long query(int x, int y) const {
        long long res = 0;
        for (int i = x; i > 0; i -= i & -i) {
            int j = upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin();
            for (; j > 0; j -= j & -j) {
                res += bit[i][j];
            }
        }
        return res;
    }

    long long rect(int x1, int y1, int x2, int y2) const {
        return query(x2, y2)
             - query(x1 - 1, y2)
             - query(x2, y1 - 1)
             + query(x1 - 1, y1 - 1);
    }
};

int a, b, n, q;

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    freopen("repair.in","r",stdin);
    freopen("repair.out","w",stdout);

    cin >> a >> b;
    cin >> n >> q;

    SparseBIT2D bit1(a), bit2(a), bit3(a);

    vector<tuple<char, int, int>> pts(n - 1);
    vector<pair<int, int>> pos;
    for(int i = 0; i < n - 1; ++i){
        char d; int x, y;
        cin >> d >> x >> y;

        pts[i] = {d, x, y};

        bit1.fake_update(x, y);
        pos.push_back({x, y});
        if(d == 'h'){
            bit1.fake_update(x + 1, y);
            pos.push_back({x + 1, y});

            bit2.fake_update(x, y);
        }
        else if(d == 'v'){
            bit1.fake_update(x, y + 1);
            pos.push_back({x, y + 1});

            bit3.fake_update(x, y);
        }
    }


    bit1.build();
    bit2.build();
    bit3.build();

    sort(begin(pos), end(pos));
    pos.erase(unique(begin(pos), end(pos)), end(pos));

    for(const pair<int, int> &p: pos){
        bit1.update(p.first, p.second, 1);
    }


    for(int i = 0; i < n - 1; ++i){
        char d; int x, y; tie(d, x, y) = pts[i];
        if(d == 'h'){
            bit2.update(x, y, 1);
        }
        else if(d == 'v'){
            bit3.update(x, y, 1);
        }
    }

    while(q--){
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int V = bit1.rect(x1, y1, x2, y2);
        int E = bit2.rect(x1, y1, x2 - 1, y2) + bit3.rect(x1, y1, x2, y2 - 1);

        cout << V - E << "\n";
    }

    return 0;
}
