// https://codeforces.com/contest/2280/problem/C
#include <bits/stdc++.h>
#include <cassert>

#ifndef ONLINE_JUDGE
#define debug(x) cerr << "[" << #x << "]: " << x << endl
#else
#define debug(x) 69
#endif

using namespace std;

typedef long long Long;
typedef long double Double;

const Double PI = acos(-1);
const Double EPS = 1e-9;
const string YES = "YES";
const string NO = "NO";
const char ENDL = '\n';

int MinGap(const vector<int>& a) {
    int N = (int)a.size();
    vector<int> diff(N - 1);
    for (int i = 0; i < N - 1; i++) {
        diff[i] = abs(a[i] - a[i + 1]);
    }
    vector<int> max_suffix_diff(N - 1);
    max_suffix_diff[N - 2] = diff[N - 2];
    for (int i = N - 3; i >= 0; i--) {
        max_suffix_diff[i] = max(max_suffix_diff[i + 1], diff[i]);
    }
    int max_diff_index = 0;
    for (int i = 1; i < N - 1; i++) {
        if (diff[i] > diff[max_diff_index]) {
            max_diff_index = i;
        }
    }

    int min_gap = diff[max_diff_index];
    int L = max_diff_index + 1;
    int max_prefix_diff = INT_MIN;
    for (int i = 0; i <= L - 2; i++) {
        max_prefix_diff = max(max_prefix_diff, diff[i]);
    }
    int inner_diff = INT_MIN;
    for (int R = L; R < N; R++) {
        int max_gap = max_prefix_diff;
        max_gap = max(max_gap, abs(a[L - 1] - 2 * a[R]));
        if (R + 1 < N) {
            max_gap = max(max_gap, abs(2 * a[L] - a[R + 1]));
        }
        if (R + 2 < N) {
            max_gap = max(max_gap, max_suffix_diff[R + 1]);
        }
        if (R > L) {
            inner_diff = max(inner_diff, 2 * diff[R - 1]);
        }
        max_gap = max(max_gap, inner_diff);
        min_gap = min(min_gap, max_gap);
    }

    return min_gap;
}

void Solve(void) {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& e : a) cin >> e;
    int min_gap = MinGap(a);
    reverse(a.begin(), a.end());
    min_gap = min(min_gap, MinGap(a));
    cout << min_gap << endl;
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--) Solve();
  return 0;
}