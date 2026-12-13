// https://codeforces.com/contest/2295/problem/C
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
  Long n, x;
  cin >> n >> x;
  vector<Long> a(n);
  for (auto& e : a) cin >> e;
  vector<Long> last = a;
  
  for (int i = 1; i < n; i++) {
    if (last[i] >= last[i - 1]) continue;
    Long b = last[i] + x;
    Long c = last[i] * x;
    if (max(b, c) < last[i - 1]) {
      cout << -1 << endl;
      return;
    }
    if (min(b, c) >= last[i - 1]) {
      last[i] = min(b, c);
    } else {
      last[i] = max(b, c);
    }
  }
  for (int i = 0; i < n; i++) {
    if (last[i] == a[i]) {
      cout << '-';
    } else if (last[i] == a[i] + x) {
      cout << '+';
    } else {
      cout  << '*';
    }
  }
  cout << endl;
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--) Solve();
  return 0;
}
