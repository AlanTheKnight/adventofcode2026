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
#include <string>
#include <vector>
using namespace std;

int val(int cur, int A) {
  if (cur == 0) return A;
  return 10 * cur + A;
}

int replVal(int cur, char from, char to) {
  string s = to_string(cur);
  for (auto& c : s)
    if (c == from) c = to;
  return stoi(s);
}

int bksp(int cur) {
  if (cur == 0 || cur < 10) return 0;
  return (int)(cur / 10);
}

int get_next(int cur, string cmnd) {
  if (cmnd.substr(1, 4) == "bksp") return bksp(cur);
  if (cmnd.substr(1, 3) == "oct") return stoi(format("{:o}", cur));
  if (cmnd.find("->") != string::npos) return replVal(cur, cmnd[1], cmnd[4]);
  if (cmnd[1] == '/') return cur / stoi(cmnd.substr(2, cmnd.length() - 3));
  if (cmnd[1] == '*') return cur * stoi(cmnd.substr(2, cmnd.length() - 3));
  return val(cur, stoi(cmnd.substr(1, cmnd.length() - 2)));
}

int main() {
  ifstream in("inputs/5.txt");

  vector<string> cmnds;
  string inp;
  while (in >> inp) {
    cmnds.push_back(inp);
  }

  set<int> result;

  deque<pii> q;  // first: number. second: rank

  q.push_back(make_pair(0, 0));

  while (!q.empty()) {
    pii u = q.front();
    q.pop_front();

    for (auto cmd : cmnds) {
      int next = get_next(u.first, cmd);
      if (!result.contains(next) && u.second < 3) {
        result.insert(next);
        q.push_back(make_pair(next, u.second + 1));
      }
    }
  }

  cout << accumulate(result.begin(), result.end(), 0) << endl;

  return 0;
}
