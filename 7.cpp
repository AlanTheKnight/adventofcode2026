#define ll long long
#define pii pair<int, int>
#define pss pair<string, string>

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

struct Node {
  int x, y;
  bool is_between = false;
  bool is_unknown = false;
  bool is_shovel = false;
  int dx, dy;
  pss parents;

  Node() = default;

  Node(int x, int y, bool is_shovel) {
    this->x = x;
    this->y = y;
    this->is_shovel = is_shovel;
  }

  Node(int dx, int dy, string from, bool is_shovel) {
    this->is_unknown = true;
    this->parents = make_pair(from, "");
    this->dx = dx;
    this->dy = dy;
    this->is_shovel = is_shovel;
  }

  Node(pss parents, bool is_shovel) {
    this->parents = parents;
    this->is_between = true;
    this->is_unknown = true;
    this->is_shovel = is_shovel;
  }
};

vector<string> split(string s, string delimiter) {
  size_t pos_start = 0, pos_end, delim_len = delimiter.length();
  string token;
  vector<string> res;

  while ((pos_end = s.find(delimiter, pos_start)) != string::npos) {
    token = s.substr(pos_start, pos_end - pos_start);
    pos_start = pos_end + delim_len;
    res.push_back(token);
  }

  res.push_back(s.substr(pos_start));
  return res;
}

map<string, Node> g;

void process(Node& n) {
  if (!n.is_unknown) return;

  if (n.is_between) {
    process(g[n.parents.first]);
    process(g[n.parents.second]);
    auto parent1 = g[n.parents.first], parent2 = g[n.parents.second];
    n.x = (parent1.x + parent2.x) / 2;
    n.y = (parent1.y + parent2.y) / 2;
  } else {
    process(g[n.parents.first]);
    auto parent1 = g[n.parents.first];
    n.x = parent1.x + n.dx;
    n.y = parent1.y + n.dy;
  }

  n.is_unknown = false;
};

int main() {
  ifstream in("inputs/7.txt");

  vector<string> known_nodes;
  string shovel_node;

  string inp;
  while (getline(in, inp, '\n')) {
    vector<string> tokens = split(inp, " ");
    string from = tokens[0];

    bool is_shovel = from == "SHOVEL";

    if (tokens[2] == "at") {
      auto coords = split(tokens[3], ",");
      g[from] = Node(stoi(coords[0]), stoi(coords[1]), is_shovel);
    } else if (tokens[2] == "between") {
      g[from] = Node(make_pair(tokens[3], tokens[5]), is_shovel);
    } else {
      auto coords = split(tokens[2], ",");
      g[from] = Node(stoi(coords[0]), stoi(coords[1]), tokens[4], is_shovel);
    }
  }

  Node& shovel = g["SHOVEL"];

  process(shovel);

  cout << shovel.x << ',' << shovel.y << endl;

  return 0;
}
