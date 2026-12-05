#define ll long long

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;

using Point = pair<int, int>;

int main() {
  ifstream in("inputs/3.txt");

  vector<string> forest;
  string s;

  while (in >> s) {
    forest.push_back(s);
  }

  int cnt = 0, ideal_cnt = 0;

  set<Point> pts;

  for (int i = 0; i < forest.size(); i++) {
    for (int j = 0; j < forest[0].length(); j++) {
      if (forest[i][j] == '#') {
        pts.insert(make_pair(i, j));
      }
    }
  }

  for (const auto& [x1, y1] : pts) {
    for (const auto& [x2, y2] : pts) {
      if (x1 == x2 && y1 == y2) continue;

      int dx = x2 - x1, dy = y2 - y1;

      auto p3 = make_pair(x2 - dy, y2 + dx);
      auto p4 = make_pair(x1 - dy, y1 + dx);

      if (pts.contains(p3) && pts.contains(p4)) {
        cnt++;
        if (dx == 0 || dy == 0) ideal_cnt++;
      }
    }
  }

  cout << ideal_cnt / 4 << endl;
  cout << cnt / 4 << endl;

  return 0;
}
