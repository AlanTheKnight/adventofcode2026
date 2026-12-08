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

string process(string s, int stop, int n = 1) {
  string substr = s.substr(n - 1, n);
  string new_s(substr.rbegin(), substr.rend());
  new_s = s + new_s;
  if (new_s.length() >= stop) return new_s;
  return process(new_s, stop, n + 1);
}

int main() {
  ifstream in("inputs/8.txt");

  string line, seed;

  getline(in, line);
  seed = line.substr(line.find(": ") + 2);

  getline(in, line);
  int start = stoi(line.substr(line.find(": ") + 2));

  getline(in, line);
  int l = stoi(line.substr(line.find(": ") + 2));

  int stop = start + l;

  cout << process(seed, stop).substr(start - 1, l) << endl;

  return 0;
}
