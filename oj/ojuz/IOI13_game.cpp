/******************************************************************************
Link: https://oj.uz/problem/view/IOI13_game
Code: IOI13_game
Time (YYYY-MM-DD-hh.mm.ss): 2026-11-11-10.25.37
*******************************************************************************/
#include<bits/stdc++.h>
using namespace std;

#ifdef __________
void init(int R, int C);
void update(int P, int Q, long long K);
long long calculate(int P, int Q, int U, int V);

#define fail(s, x...) do { \
		fprintf(stderr, s "\n", ## x); \
		exit(1); \
	} while(0)

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);

    int R, C, N;
    int P, Q, U, V;
    long long K;
    int i, type;

	cin >> R >> C >> N;

    init(R, C);

	for (i = 0; i < N; i++) {
        cin >> type;
        if (type == 1) {
            cin >> P >> Q >> K;
            update(P, Q, K);
        } else if (type == 2) {
            cin >> P >> Q >> U >> V;
            cout << calculate(P, Q, U, V) << "\n";
        } else
			fail("Invalid action type in input file.");
	}

    return 0;
}
#else
#include "game.h"
#endif

const int MAX_X = 750000;
const int MAX_Y = 15500000;

struct NodeY { int lc, rc; long long val; };
struct NodeX { int lc, rc, rootY; };

NodeX poolX[MAX_X];
NodeY poolY[MAX_Y];
int szX = 0, szY = 0;

long long gcd2(long long X, long long Y) {
    long long tmp;
    while (X != Y && Y != 0) {
        tmp = X;
        X = Y;
        Y = tmp % Y;
    }
    return X;
}

struct DynamicSegTree2D {
    long long MAXX, MAXY;
    int rootX;

    inline int newNodeY() {
        if (szY >= MAX_Y - 1) return 0;
        int id = ++szY;
        poolY[id] = {0, 0, 0LL};
        return id;
    }

    inline int newNodeX() {
        if (szX >= MAX_X - 1) return 0;
        int id = ++szX;
        poolX[id] = {0, 0, 0};
        return id;
    }

    void update_y(int &idy, long long ly, long long ry, long long y, long long val) {
        if (!idy) {
            idy = newNodeY();
            if (!idy) return;
        }
        if (ly == ry) {
            poolY[idy].val = val;
            return;
        }
        long long mid = ly + (ry - ly) / 2;
        if (y <= mid) update_y(poolY[idy].lc, ly, mid, y, val);
        else          update_y(poolY[idy].rc, mid + 1, ry, y, val);

        long long left_val = poolY[idy].lc ? poolY[poolY[idy].lc].val : 0LL;
        long long right_val = poolY[idy].rc ? poolY[poolY[idy].rc].val : 0LL;
        poolY[idy].val = gcd2(left_val, right_val);
    }

    long long query_y(int idy, long long ly, long long ry, long long qly, long long qry) const {
        if (!idy || qly > ry || qry < ly) return 0LL;
        if (qly <= ly && ry <= qry) return poolY[idy].val;

        long long mid = ly + (ry - ly) / 2;
        return gcd2(query_y(poolY[idy].lc, ly, mid, qly, qry),
                        query_y(poolY[idy].rc, mid + 1, ry, qly, qry));
    }

    void update_x(int &idx, long long lx, long long rx, long long x, long long y, long long val) {
        if (!idx) {
            idx = newNodeX();
            if (!idx) return;
        }
        if (lx == rx) {
            update_y(poolX[idx].rootY, 1, MAXY, y, val);
            return;
        }

        long long mid = lx + (rx - lx) / 2;
        if (x <= mid) update_x(poolX[idx].lc, lx, mid, x, y, val);
        else          update_x(poolX[idx].rc, mid + 1, rx, x, y, val);

        long long left_val = poolX[idx].lc ? query_y(poolX[poolX[idx].lc].rootY, 1, MAXY, y, y) : 0LL;
        long long right_val = poolX[idx].rc ? query_y(poolX[poolX[idx].rc].rootY, 1, MAXY, y, y) : 0LL;

        update_y(poolX[idx].rootY, 1, MAXY, y, gcd2(left_val, right_val));
    }

    long long query_x(int idx, long long lx, long long rx, long long qlx, long long qrx, long long qly, long long qry) const {
        if (!idx || qlx > rx || qrx < lx) return 0LL;
        if (qlx <= lx && rx <= qrx) return query_y(poolX[idx].rootY, 1, MAXY, qly, qry);

        long long mid = lx + (rx - lx) / 2;
        return gcd2(query_x(poolX[idx].lc, lx, mid, qlx, qrx, qly, qry),
                        query_x(poolX[idx].rc, mid + 1, rx, qlx, qrx, qly, qry));
    }

    void build(long long _MAXX, long long _MAXY) {
        MAXX = _MAXX;
        MAXY = _MAXY;
        szX = 0;
        szY = 0;
        poolX[0] = {0, 0, 0};
        poolY[0] = {0, 0, 0LL};
        rootX = newNodeX();
    }

    void update(long long x, long long y, long long val) {
        update_x(rootX, 1, MAXX, x, y, val);
    }

    long long get(long long x1, long long y1, long long x2, long long y2) const {
        return query_x(rootX, 1, MAXX, x1, x2, y1, y2);
    }
};

DynamicSegTree2D ST;

void init(int R, int C) {
    ST.build(R + 5, C + 5);
}

void update(int P, int Q, long long K) {
    ++P; ++Q;
    ST.update(P, Q, K);
}

long long calculate(int P, int Q, int U, int V) {
    ++P; ++Q; ++U; ++V;
    return ST.get(P, Q, U, V);
}
