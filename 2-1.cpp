#define ll long long

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;

int calc(int a, int b) {
  if (a < b)
    return b - a;
  else
    return (b + 6) - a;
}

int main() {
  ifstream in("inputs/2.txt");

  string prog;

  in >> prog;

  map<char, int> dist = {{'r', 0}, {'o', 1}, {'y', 2},
                         {'g', 3}, {'b', 4}, {'v', 5}};

  map<char, int> cnt;
  for (auto x : prog) cnt[x]++;

  ll ans = 0;

  char prev, cur;

  for (int i = 0; i < prog.length(); i++) {
    cur = prog[i];
    prev = i > 0 ? prog[i - 1] : 'r';
    ans += calc(dist[prev], dist[cur]);
  }

  cout << ans << endl;

  ans = 0;
  prev = 'r';

  for (char c : string("rvbgyo")) {
    if (cnt[c] == 0) continue;
    ans += calc(dist[prev], dist[c]);
    ans += (cnt[c] - 1) * 6;
    prev = c;
  }

  cout << ans << endl;
}
