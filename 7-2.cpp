#define ll long long

#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// Exact rational number, always kept normalized (den > 0, gcd = 1).
struct Frac {
  ll num = 0, den = 1;

  Frac(ll n = 0, ll d = 1) : num(n), den(d) { norm(); }

  void norm() {
    if (den < 0) num = -num, den = -den;
    ll g = gcd(num < 0 ? -num : num, den);
    if (g > 1) num /= g, den /= g;
  }

  Frac operator+(const Frac& o) const { return {num * o.den + o.num * den, den * o.den}; }
  Frac operator-(const Frac& o) const { return {num * o.den - o.num * den, den * o.den}; }
  Frac operator*(const Frac& o) const { return {num * o.num, den * o.den}; }
  Frac operator/(const Frac& o) const { return {num * o.den, den * o.num}; }
  bool zero() const { return num == 0; }
};

// One linear equation: sum(coef[var] * var) = rhs
struct Row {
  map<int, Frac> coef;
  Frac rhs;
};

// Line types:
//   A is at x,y                -> A = c
//   A is dx,dy from B          -> A - B = d
//   A is between B and C       -> 2A - B - C = 0
// Names may be defined several times, so every line is an equation.
// Solve x and y separately with incremental Gauss-Jordan elimination.

map<string, int> ids;

int id(const string& name) {
  auto [it, _] = ids.try_emplace(name, ids.size());
  return it->second;
}

vector<string> split(const string& s, char delim) {
  vector<string> res;
  string tok;
  stringstream ss(s);
  while (getline(ss, tok, delim)) res.push_back(tok);
  return res;
}

void add_to(map<int, Frac>& m, int k, Frac v) {
  Frac r = m[k] + v;
  if (r.zero())
    m.erase(k);
  else
    m[k] = r;
}

// Returns pivot column -> fully reduced row.
map<int, Row> solve(const vector<Row>& rows) {
  map<int, Row> piv;

  for (Row r : rows) {
    // Eliminate all existing pivots from the new row.
    for (auto& [col, prow] : piv) {
      auto it = r.coef.find(col);
      if (it == r.coef.end()) continue;
      Frac f = it->second;
      for (auto& [k, v] : prow.coef) add_to(r.coef, k, Frac(0) - f * v);
      r.rhs = r.rhs - f * prow.rhs;
    }

    if (r.coef.empty()) {
      if (!r.rhs.zero()) throw runtime_error("inconsistent system");
      continue;  // redundant equation
    }

    // Normalize on the first variable and make it a new pivot.
    auto [col, f] = *r.coef.begin();
    for (auto& [k, v] : r.coef) v = v / f;
    r.rhs = r.rhs / f;

    // Remove the new pivot variable from all older rows.
    for (auto& [pcol, prow] : piv) {
      auto it = prow.coef.find(col);
      if (it == prow.coef.end()) continue;
      Frac g = it->second;
      for (auto& [k, v] : r.coef) add_to(prow.coef, k, Frac(0) - g * v);
      prow.rhs = prow.rhs - g * r.rhs;
    }

    piv[col] = r;
  }

  return piv;
}

Frac value_of(const map<int, Row>& piv, int var) {
  auto it = piv.find(var);
  if (it == piv.end() || it->second.coef.size() != 1)
    throw runtime_error("variable is not determined");
  return it->second.rhs;
}

int main() {
  ifstream in("inputs/7.txt");

  vector<Row> eq[2];  // [0] = x, [1] = y

  string line;
  while (getline(in, line)) {
    if (line.empty()) continue;
    vector<string> t = split(line, ' ');
    int a = id(t[0]);

    if (t[2] == "at") {
      auto c = split(t[3], ',');
      for (int k = 0; k < 2; k++) eq[k].push_back({{{a, Frac(1)}}, Frac(stoll(c[k]))});
    } else if (t[2] == "between") {
      int b = id(t[3]), c = id(t[5]);
      for (int k = 0; k < 2; k++) {
        Row r;
        add_to(r.coef, a, Frac(2));
        add_to(r.coef, b, Frac(-1));
        add_to(r.coef, c, Frac(-1));
        eq[k].push_back(r);
      }
    } else {
      auto d = split(t[2], ',');
      int b = id(t[4]);
      for (int k = 0; k < 2; k++) {
        Row r;
        add_to(r.coef, a, Frac(1));
        add_to(r.coef, b, Frac(-1));
        r.rhs = Frac(stoll(d[k]));
        eq[k].push_back(r);
      }
    }
  }

  map<int, Row> piv[2] = {solve(eq[0]), solve(eq[1])};

  for (string name : {"SHOVEL", "X"}) {
    Frac x = value_of(piv[0], id(name)), y = value_of(piv[1], id(name));
    cout << name << ": ";
    if (x.den == 1 && y.den == 1)
      cout << x.num << ',' << y.num << endl;
    else
      cout << x.num << '/' << x.den << ',' << y.num << '/' << y.den << endl;
  }

  return 0;
}
