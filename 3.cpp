#define ll long long

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;

int main() {
  ifstream in("inputs/3.txt");

  vector<string> forest;
  string s;

  while (in >> s) {
    forest.push_back(s);
  }

  int n = forest.size();

  int cnt = 0;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (forest[i][j] == '#') {
        for (int side = 1; side < n - i && side < n - j; side++) {
          if (forest[i + side][j] == '#' && forest[i][j + side] == '#' &&
              forest[i + side][j + side] == '#') {
            cnt++;
          }
        }
      }
    }
  }

  cout << cnt << endl;

  return 0;
}
