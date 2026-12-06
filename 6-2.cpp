#define ll long long
#define pii pair<int, int>

#include <algorithm>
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

map<int, int> bfs(map<int, vector<int>>& g, int src) {
  map<int, int> d{{src, 0}};
  deque<int> q{src};
  while (!q.empty()) {
    int u = q.front();
    q.pop_front();
    for (int v : g[u])
      if (!d.count(v)) {
        d[v] = d[u] + 1;
        q.push_back(v);
      }
  }
  return d;
}

int main() {
  ifstream in("inputs/6.txt");

  map<int, vector<int>> g;
  vector<int> corners;

  string inp;
  while (in >> inp) {
    auto pos = inp.find('-');
    int from = stoi(inp.substr(0, pos));
    stringstream to(inp.substr(pos + 1, inp.length() - pos));
    string segment;
    while (getline(to, segment, ',')) {
      int target = stoi(segment);
      g[from].push_back(target);
      g[target].push_back(from);
    }
  }

  for (auto const& [node, edges] : g) {
    if (edges.size() == 2) corners.push_back(node);
  }

  // the graph itself is of size NxN, where N=sqrt(number of nodes)
  // the distance between corner to center is (N - 1)
  int n = sqrt(g.size());

  int A = corners[0];
  auto dA = bfs(g, A);
  int B = -1;
  for (int c : corners)
    if (dA[c] == n - 1) {
      B = c;
      break;
    }
  auto dB = bfs(g, B);

  auto apply = [](int t, pii p) {
    int x = p.first, y = p.second;
    if (t & 4) swap(x, y);
    if (t & 1) x = -x;
    if (t & 2) y = -y;
    return pii{x, y};
  };

  // layout coords: A=(0,0), B=(n-1,0)
  map<int, pii> pos;
  for (auto& [v, _] : g)
    pos[v] = {(dA[v] - dB[v] + n - 1) / 2, (dA[v] + dB[v] - (n - 1)) / 2};

  pii t1{47, 30}, t2{29, 59}, t3{56, 35};
  for (int t = 0; t < 8; t++) {
    pii a = apply(t, pos[1]), b = apply(t, pos[2]), c = apply(t, pos[3]);
    pii off{t1.first - a.first, t1.second - a.second};
    if (b.first + off.first == t2.first && b.second + off.second == t2.second &&
        c.first + off.first == t3.first && c.second + off.second == t3.second) {
      pii r = apply(t, pos[2026]);
      cout << r.first + off.first << "," << r.second + off.second << endl;
    }
  }

  return 0;
}
