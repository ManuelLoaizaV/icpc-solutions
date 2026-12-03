// https://coj.157-180-26-18.sslip.io/24h/problems/3303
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

vector<int> smallest_factor;
vector<bool> prime;
vector<int> primes;

// Computes primes, smallest prime factors and prime flags up to N.
// Time complexity: O(N lg lg N).
void Sieve(int maximum) {
  maximum = std::max(maximum, 1);
  smallest_factor.assign(maximum + 1, 0);
  prime.assign(maximum + 1, true);
  prime[0] = prime[1] = false;
  primes = {};
  for (int p = 2; p <= maximum; p++) {
    if (prime[p]) {
      smallest_factor[p] = p;
      primes.push_back(p);
      for (int64_t m = int64_t(p) * p; m <= maximum; m += p) {
        if (prime[m]) {
          prime[m] = false;
          smallest_factor[m] = p;
        }
      }
    }
  }
}

// Returns true if n is prime, false otherwise.
// Time complexity: O(1) if n <= N, O(sqrt n) otherwise.
bool IsPrime(int64_t n) {
  int64_t sieve_max = int64_t(smallest_factor.size()) - 1;
  assert(1 <= n && n <= sieve_max * sieve_max);
  if (n <= sieve_max)
    return prime[n];
  for (int64_t p : primes) {
    if (p * p > n)
      break;
    if (n % p == 0)
      return false;
  }
  return true;
}

// Returns the prime factorization of n as a vector of (prime, exponent) pairs.
// Time complexity: O(lg n) if n <= N, O(sqrt n) otherwise.
template <typename T> vector<pair<T, int>> PrimeFactorize(T n) {
  int64_t sieve_max = int64_t(smallest_factor.size()) - 1;
  assert(1 <= n && n <= sieve_max * sieve_max);
  vector<pair<T, int>> factors;
  if (n <= sieve_max) {
    while (n != 1) {
      int p = smallest_factor[n];
      int exponent = 0;
      do {
        n /= p;
        exponent++;
      } while (n % p == 0);
      factors.emplace_back(p, exponent);
    }
    return factors;
  }
  for (int64_t p : primes) {
    if (p * p > n)
      break;
    if (n % p != 0)
      continue;
    int exponent = 0;
    do {
      n /= p;
      exponent++;
    } while (n % p == 0);
    factors.emplace_back(p, exponent);
  }
  if (n > 1)
    factors.emplace_back(n, 1);
  return factors;
}

template<typename T>
vector<T> GenerateFactors(const vector<pair<T, int>>& prime_factors) {
  vector<T> factors{1};
  for (auto [p, exponent] : prime_factors) {
    int before_size = (int)factors.size();
    for (int i = 0; i < exponent * before_size; i++)
      factors.push_back(factors[factors.size() - before_size] * p);
  }
  return factors;
}

const int MAX_N = 1000000;

void Solve(void) {
    Sieve(MAX_N);
    int N;
    cin >> N;
    vector<int> A(N);
    for (auto& e : A) cin >> e;

    unordered_map<int, vector<int>> indices;
    for (int i = 0; i < N; i++) {
      vector<int> factors = GenerateFactors(PrimeFactorize(A[i]));
      for (int factor : factors) {
        if (factor == 1) continue;
        if (indices.count(factor)) {
          indices[factor].push_back(i);
        } else {
          indices[factor] = {i};
        }
      }
    }

    int Q;
    cin >> Q;
    for (int q = 0; q < Q; q++) {
      int L, R, K;
      cin >> L >> R >> K;
      L--;
      R--;
      int cnt = 0;
      if (K == 1) {
        cnt = R - L + 1;
      } else if (indices.count(K)) {
        cnt = upper_bound(indices[K].begin(), indices[K].end(), R) - lower_bound(indices[K].begin(), indices[K].end(), L);
      }
      cout << cnt << endl;
    }
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int t = 1;
  // cin >> t;
  while (t--) Solve();
  return 0;
}
