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
int N, M, ans;
vector<int> adj[MN]; // tree edges
vector<pii> cross; // non-tree edges

// dsu
struct DSU {
  int par[MN];
  DSU() { for (int i=0; i<MN; i++) par[i] = i; }
  int find(int u) {
    if (par[u] == u) return u;
    return par[u] = find(par[u]);
  }
};
DSU dsu;

// tree compression
int rep[MN], anc[MN]; // rep: comp. node along the path / anc: par in the comp. tree

vector<int> nodes; // compressed nodes
int node_id(int u) { return lower_bound(all(nodes), u) - nodes.begin(); }

struct Edge {
  int u, v, c; // c: tree edge(1) or not(0)
  bool operator<(const Edge &E) const { return tie(u, v, c) < tie(E.u, E.v, E.c); }
};
vector<Edge> edges;
int edge_id(Edge e) { return lower_bound(all(edges), e) - edges.begin(); }

// compressed graph
struct Graph {
  bitset<80> E, vst;
  vector<vector<int>> G{80};

  void build() {
    for (int i=0; i<sz(edges); i++) {
      auto [u, v, c] = edges[i];
      if (E.test(i)) {
        int ui = node_id(u), vi = node_id(v);
        G[ui].push_back(vi), G[vi].push_back(ui);
      }
    }
  }

  void dfs(int u) {
    if (vst[u]) return;
    vst[u] = 1;
    for (auto v: G[u]) dfs(v);
  }

  bool check_cycle() {
    // check if connected
    int comps = 0;
    for (int u=0; u<sz(nodes); u++) {
      if (sz(G[u]) == 0) continue;
      if (!vst[u]) dfs(u), comps++;
    }
    if (comps != 1) return false;

    // check if deg == 2
    for (auto &ue: G) {
      if (sz(ue) != 0 && sz(ue) != 2) return false;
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
      cross.push_back({u, v}); // non-tree edge
      rep[u] = u, rep[v] = v;
    }
  }

  // tree compression
  compress(1, 0);
  for (int u=1; u<=N; u++) {
    if (rep[u] == u) {
      nodes.push_back(u);
      if (anc[u]) edges.push_back({u, anc[u], 1});
    }
  }
  for (auto [u, v]: cross) edges.push_back({u, v, 0});

  sort(all(edges));

  // prepare cycle basis
  bitset<80> cyc[16];

  for (int i=0; i<sz(cross); i++) {
    auto [u, v] = cross[i];
    cyc[i].flip(edge_id({u, v, 0}));

    while (u) {
      if (anc[u]) cyc[i].flip(edge_id({u, anc[u], 1}));
      u = anc[u];
    }
    while (v) {
      if (anc[v]) cyc[i].flip(edge_id({v, anc[v], 1}));
      v = anc[v];
    }
  }

  // count cycles
  for (int m=1; m<1<<sz(cross); m++) {
    Graph G;
    for (int i=0; i<sz(cross); i++) {
      if (m>>i & 1) G.E ^= cyc[i];
    }

    G.build();
    ans += G.check_cycle();
  }

  cout << ans << endl;

  ////////////////////////////////
  return 0;
}
