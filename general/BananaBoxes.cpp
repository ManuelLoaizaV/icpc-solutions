// https://codeforces.com/contest/2295/problem/B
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
  Long n;
  cin >> n;
  vector<Long> p(n + 2);
  p[n + 1] = 1;
  for (int i = 1; i <= n; i++) {
    int id;
    cin >> id;
    p[id] = i;
  }
  Long steps = 0LL;
  for (int i = n; i >= 1; i--) {
    steps += abs(p[i + 1] - p[i]);
  }
  cout << steps << endl;
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--) Solve();
  return 0;
}
