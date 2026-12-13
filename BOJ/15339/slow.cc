#include <bits/stdc++.h>
#define endl "\n"
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using namespace std;
using lld = long long;
using pii = pair<int, int>;
using pll = pair<lld, lld>;

////////////////////////////////////////////////////////////////
const int MN = 101010;
// rep: compressed node along the path
int N, M, vst[MN], par[MN], rep[MN], anc[MN], ans;
vector<int> adj[MN]; // tree edges
vector<pii> X; // non-tree edges

struct DSU {
  int par[MN];
  DSU() { for (int i=0; i<MN; i++) par[i] = i; }
  int find(int u) {
    if (par[u] == u) return u;
    return par[u] = find(par[u]);
  }
};
DSU dsu;

struct Edge {
  int u, v, c; // c: tree edge(1) or not(0)
  bool operator<(const Edge &E) const { return tie(u, v, c) < tie(E.u, E.v, E.c); }
};

struct Graph {
  set<int> V;
  set<Edge> E;
  map<int, vector<int>> G;
  set<int> vst;

  void add(int u, int v, int c) { // xor edge
    if (u > v) swap(u, v);
    if (E.count({u, v, c})) E.erase({u, v, c});
    else E.insert({u, v, c});
  }

  void add_path(int u, int c) {
    while (u) {
      if (anc[u]) add(u, anc[u], c);
      u = anc[u];
    }
  }

  void build() {
    for (auto [u, v, c]: E) {
      V.insert(u), V.insert(v);
      G[u].push_back(v), G[v].push_back(u);
    }
  }

  void dfs(int u) {
    if (vst.count(u)) return;
    vst.insert(u);
    for (auto v: G[u]) dfs(v);
  }

  bool check_cycle() {
    // check if connected
    int comps = 0;
    for (auto u: V) {
      if (!vst.count(u)) dfs(u), comps++;
    }
    if (comps != 1) return false;

    // check if deg == 2
    for (auto [_, edges]: G) {
      if (sz(edges) != 2) return false;
    }

    return true;
  }
};

void compress(int u, int p) {
  for (auto v: adj[u]) {
    if (v == p) continue;
    compress(v, u);

    if (rep[v]) {
      if (!rep[u]) rep[u] = rep[v]; // one child
      else {
        if (rep[u] != u) anc[rep[u]] = u;
        anc[rep[v]] = u;
        rep[u] = u; // mark as compressed node
      }
    }
  }
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  ////////////////////////////////

  cin >> N >> M;
  for (int i=0; i<M; i++) {
    int u, v; cin >> u >> v;
    int pu = dsu.find(u), pv = dsu.find(v);
    if (pu != pv) {
      dsu.par[pv] = pu;
      adj[u].push_back(v);
      adj[v].push_back(u);
    } else {
      X.push_back({u, v}); // non-tree edge
      rep[u] = u, rep[v] = v;
    }
  }

  compress(1, 0);

  // count cycles
  for (int m=0; m<1<<sz(X); m++) {
    Graph G;
    for (int i=0; i<sz(X); i++) {
      if (m>>i & 1) {
        auto [u, v] = X[i];
        G.add(u, v, 0);
        G.add_path(u, 1);
        G.add_path(v, 1);
      }
    }

    G.build();
    ans += G.check_cycle();
  }

  cout << ans << endl;

  ////////////////////////////////
  return 0;
}
