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

  int result;

  deque<pii> q;  // first: number. second: rank
  map<int, bool> visited;

  for (auto corner : corners) {
    q.push_back(make_pair(corner, 0));
  }

  while (!q.empty()) {
    pii u = q.front();
    q.pop_front();

    for (auto node : g[u.first]) {
      if (!visited[node]) {
        visited[node] = true;
        q.push_back(make_pair(node, u.second + 1));

        if (u.second + 1 == n - 1) {
          result = node;
          break;
        }
      }
    }
  }

  cout << result << endl;

  return 0;
}
