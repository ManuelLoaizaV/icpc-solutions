// https://codeforces.com/contest/2295/problem/A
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
  int mn = INT_MAX;
  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    if ((x - 1) % 3 == 1) continue;
    mn = min(mn, x);
  }
  if (mn == INT_MAX) {
    cout << -1 << endl;
  } else {
    cout << mn << endl;
  }
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--) Solve();
  return 0;
}
