// https://codeforces.com/contest/2295/problem/D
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
  string s;
  cin >> s;
  Long cnt = 0LL;
  Long points = 2LL;
  for (int i = 1; i < n; i++) {
    if (s[i] == 'L') {
      if (s[i - 1] == 'L') {
        points++;
      } else if (s[i - 1] == 'R') {
        cnt += (points - 1LL);
        points++;
      } else {
        points = 2LL;
      }
    } else if (s[i] == 'R') {
      if (s[i - 1] == 'R') {
        points++;
      } else if (s[i - 1] == 'L') {
        cnt += (points - 1LL);
        points++;
      } else {
        points = 2LL;
      }
    } else if (s[i] == 'U') {
      if (s[i - 1] == 'U') {
        points++;
      } else if (s[i - 1] == 'D') {
        cnt += (points - 1LL);
        points++;
      } else {
        points = 2LL;
      }
    } else {
      if (s[i - 1] == 'D') {
        points++;
      } else if (s[i - 1] == 'U') {
        cnt += (points - 1LL);
        points++;
      } else {
        points = 2LL;
      }
    }
  }
  cout << cnt << endl;
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--) Solve();
  return 0;
}
