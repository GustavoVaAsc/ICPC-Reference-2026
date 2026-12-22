// 3D Fenwick tree: point add, box sum. O(log^3) per op. 0-indexed.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

class FenwickTree3D {
private:
    int n;
    vector<vector<vector<ll>>> bit;

public:
    FenwickTree3D(int _n) : n(_n + 1) {
        bit = vector<vector<vector<ll>>>(n, vector<vector<ll>>(n, vector<ll>(n, 0)));
    }

    ll sum(int x, int y, int z) { // sum over [0..x] x [0..y] x [0..z]
        ll ret = 0;
        for (int i = x; i >= 0; i = (i & (i + 1)) - 1)
            for (int j = y; j >= 0; j = (j & (j + 1)) - 1)
                for (int k = z; k >= 0; k = (k & (k + 1)) - 1)
                    ret += bit[i][j][k];
        return ret;
    }

    ll sum(int x1, int y1, int z1, int x2, int y2, int z2) { // inclusive box [x1..x2] x [y1..y2] x [z1..z2]
        int high[3] = {x2, y2, z2};
        int low[3] = {x1 - 1, y1 - 1, z1 - 1};
        ll ret = 0;
        for (int i = 0; i < 8; i++) {
            int xt = i & (1 << 0) ? low[0] : high[0];
            int yt = i & (1 << 1) ? low[1] : high[1];
            int zt = i & (1 << 2) ? low[2] : high[2];
            ret += (__builtin_popcount(i) & 1 ? -1 : 1) * sum(xt, yt, zt);
        }
        return ret;
    }

    void add(int x, int y, int z, ll delta) {
        for (int i = x; i < n; i = i | (i + 1))
            for (int j = y; j < n; j = j | (j + 1))
                for (int k = z; k < n; k = k | (k + 1))
                    bit[i][j][k] += delta;
    }
};
