// https://codeforces.com/contest/2292/problem/F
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

// DS using union by size and path compression.
// alpha is the inverse Ackermann function.
struct DisjointSets {
  int elements_n;
  int components_n;
  vector<int> parent;  // Set representatives satisfy parent[u] == u.
  vector<int> size;  // Component size at representatives.

  // Creates n singleton sets.
  // Time complexity: O(n).
  DisjointSets(int n = -1) { if (n >= 0) Init(n); };
  void Init(int n) {
    parent.resize(n);
    iota(parent.begin(), parent.end(), 0);
    size.assign(n, 1);
    elements_n = n;
    components_n = n;
  }

  // Unites the dynamic sets that contain u and v.
  // Returns true if they were in differente sets.
  // Time complexity: O(alpha(n)) amortized.
  bool Union(int u, int v) {
    u = FindSet(u);
    v = FindSet(v);
    if (u == v) return false;
    if (size[u] > size[v]) swap(u, v);
    parent[u] = v;
    size[v] += size[u];
    components_n--;
    return true;
  }

  // Returns the representative of the set containing u.
  // Applies path compression.
  // Time complexity: O(alpha(n)) amortized.
  int FindSet(int u) {
    if (u != parent[u]) parent[u] = FindSet(parent[u]);
    return parent[u];
  }

  // Returns the number of elements in the set containing u.
  // Time complexity: O(alpha(n)) amortized.
  int SetSize(int u) {
    return size[FindSet(u)];
  }

  // Returns whether u and v belong to the same set.
  // Time complexity: O(alpha(n)) amortized.
  bool Connected(int u, int v) {
    return FindSet(u) == FindSet(v);
  }

  int ComponentsCount(void) const {
    return components_n;
  }
};

const int MAX_N = 100000;
vector<int> adj[2][MAX_N];
int status[2][MAX_N];
bool alternating_path;

void DFS(int c, int u) {
    status[c][u] = 1;
    for (int v : adj[c][u]) {
        if (status[1 - c][v] == 0) {
            DFS(1- c, v);
        } else if (status[1 - c][v] == 1) {
            alternating_path = true;
        }
    }
    status[c][u] = 2;
}

void Solve(void) {
    int N, M;
    cin >> N >> M;
    for (int c = 0; c < 2; c++) {
        for (int u = 0; u < N; u++) {
            status[c][u] = 0;
        }
    }

    DisjointSets dsu(N);
    for (int i = 0; i < M; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        u--;
        v--;
        c--;
        adj[c][u].push_back(v);
        adj[c][v].push_back(u);
        dsu.Union(u, v);
    }

    set<int> alternating_components;
    for (int c = 0; c < 2; c++) {
        for (int u = 0; u < N; u++) {
            if (status[c][u] == 0) {
                alternating_path = false;
                DFS(c, u);
                if (alternating_path) {
                    alternating_components.insert(dsu.FindSet(u));
                }
            }
        }
    }
    cout << alternating_components.size() << endl;

    for (int c = 0; c < 2; c++) {
        for (int u = 0; u < N; u++) {
            adj[c][u].clear();
        }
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