#include <bits/stdc++.h>
#define endl "\n"
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using namespace std;
using lld = long long;
using pii = pair<int, int>;
using pll = pair<lld, lld>;

////////////////////////////////////////////////////////////////
const int MX = 1e5+5;
const int B = 1<<8;
lld N, large[MX], ans = 0;
vector<int> lines[MX]; // vertical lines

lld H(int x, int y) { return (lld)x * MX + y; }

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  ////////////////////////////////

  cin >> N;
  for (int i=0; i<N; i++) {
    int x, y;
    cin >> x >> y;
    lines[x].push_back(y);
  }

  for (int x=0; x<MX; x++) {
    if (sz(lines[x]) >= B) large[x] = 1;
  }

  // large, all
  for (int i=0; i<MX; i++) {
    if (!large[i]) continue;
    vector<int> S(MX);
    for (auto y: lines[i]) S[y] = 1;

    for (int j=0; j<MX; j++) {
      if (i == j) continue;
      if (large[j] && j > i) continue; // avoid double counting (large, large)

      int cnt = 0;
      for (auto y: lines[j]) cnt += S[y];
      ans += (lld)cnt * (cnt-1) / 2;
    }
  }

  // small, small
  vector<vector<int>> xs(MX); // y to x of small lines
  for (int i=0; i<MX; i++) {
    if (large[i]) continue;
    for (auto y: lines[i]) xs[y].push_back(i);
  }

  vector<int> cnt(MX);
  for (int y=0; y<MX; y++) {
    for (auto x: xs[y]) {
      for (auto y2: lines[x]) {
        if (y2 > y) ans += cnt[y2]++;
      }
    }

    // reset
    for (auto x: xs[y]) {
      for (auto y2: lines[x]) {
        if (y2 > y) cnt[y2]--;
      }
    }
  }

  // print ans
  cout << ans << endl;

  ////////////////////////////////
  return 0;
}
