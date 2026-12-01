#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
  ifstream in("inputs/1.txt");

  map<int, int> nums;
  int x;

  while (in >> x) {
    nums[x]++;
  }

  vector<pair<int, int>> freq(nums.begin(), nums.end());
  sort(freq.begin(), freq.end(), [](const auto &a, const auto &b) {
    return a.second < b.second;
  });

  long long ans = 1LL * freq[0].first * freq[1].first * freq[2].first;

  cout << ans << endl;
}
