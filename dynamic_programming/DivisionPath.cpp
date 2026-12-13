// https://codeforces.com/contest/2295/problem/E
#include <bits/stdc++.h>
#include <cassert>

#ifndef ONLINE_JUDGE
#define debug(x) cerr << "[" << #x << "]: " << x << endl
#else
#define debug(x) 69
#endif

using namespace std;

using Long = long long;
using Double = long double;

const Double PI = acos(-1);
const Double EPS = 1e-9;
const string YES = "YES";
const string NO = "NO";
const char ENDL = '\n';

void Solve(void) {
  int n;
  cin >> n;
  vector<pair<int, int>> exponents;
  int max_x = 0;
  int max_y = 0;
  for (int i = 0; i < n; i++) {
    int x, y;
    cin >> x >> y;
    exponents.emplace_back(x, y);
    max_x = max(max_x, x);
    max_y = max(max_y, y);
  }

  vector<vector<int>> cnt(max_x + 1, vector<int>(max_y + 1, 0));
  vector<vector<int>> dp(max_x + 1, vector<int>(max_y + 1, 0));
  for (int i = 0; i < n; i++) {
    cnt[exponents[i].first][exponents[i].second]++;
  }
  for (int y = 1; y <= max_y; y++) {
    for (int x = 1; x <= max_x; x++) {
      dp[x][y] = cnt[x][y] + max(dp[x - 1][y], dp[x][y - 1]);
    }
  }
  cout << dp[max_x][max_y] << endl;
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--) Solve();
  return 0;
}
