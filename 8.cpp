#define ll long long
#define pii pair<int, int>
#define pss pair<string, string>

#include <algorithm>
#include <cmath>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// Position p (0-indexed) in the string built by 8.cpp's process():
// step n appends reverse(s.substr(n - 1, n)), so block n starts at
// B_n = L0 + n(n-1)/2 and its k-th char is s[2n - 2 - k].
char getCharAt(const string& seed, ll p) {
  ll L0 = seed.length();

  while (p >= L0) {
    // find the block n containing p: B_n <= p < B_{n+1}
    ll n = (ll)((1 + sqrtl(1 + 8.0L * (p - L0))) / 2);

    ll k = p - (L0 + n * (n - 1) / 2);
    p = 2 * n - 2 - k;
  }

  return seed[p];
}

int main() {
  ifstream in("inputs/8.txt");

  string line, seed;

  getline(in, line);
  seed = line.substr(line.find(": ") + 2);

  getline(in, line);
  ll start = stoll(line.substr(line.find(": ") + 2));

  getline(in, line);
  ll l = stoll(line.substr(line.find(": ") + 2));

  string res = "";

  for (ll i = start; i < start + l; i++) {
    res += getCharAt(seed, i - 1);
  }

  cout << res << endl;

  // ------- PART 2 ---------

  ll start2 = start + 100000000000000LL;

  res = "";

  for (ll i = start2; i < start2 + l; i++) {
    res += getCharAt(seed, i - 1);
  }

  cout << res << endl;

  return 0;
}
