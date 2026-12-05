#define ll long long

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;

bool check(string s, int k) {
  vector<char> rep(k, '?');
  for (int i = 0; i < s.length(); i++) {
    if (s[i] == '?') continue;
    char& r = rep[i % k];
    if (r == '?')
      r = s[i];
    else if (r != s[i])
      return false;
  }
  return true;
}

int solve(string s) {
  for (int k = 1; k <= s.length(); k++) {
    if (check(s, k)) return k;
  }
  return 0;
}

int main() {
  ifstream in("inputs/4.txt");

  ll ans = 0;

  string bigbigbarcode;

  string s;
  while (in >> s) {
    ans += solve(s);
    bigbigbarcode += s;
  }

  ll ans2 = solve(bigbigbarcode);

  cout << ans << endl;

  cout << ans2 << endl;
}