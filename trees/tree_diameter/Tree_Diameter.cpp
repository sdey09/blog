#include <iostream>
#include<vector>
#include<map>
#include <climits>
#include<algorithm>
#include <queue>

#define ll long long
using namespace std;

struct edge {
    ll nd, level;
};

pair<ll, ll> bfs(ll src, ll n, vector<vector<ll>>& gp) {
    vector<ll> dist(n + 1, -1);
    queue<ll> q;
    q.push(src);
    dist[src] = 0;

    ll far = src;
    while (!q.empty()) {
        ll u = q.front(); q.pop();
        if (dist[u] > dist[far]) far = u;
        for (ll v : gp[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
    return {far, dist[far]};
}

int main(){
    ll n;
    cin >> n;
    vector<vector<ll>> gp(n+1);

    for(ll i = 0; i < n-1; i++){
        ll a, b;
        cin >> a >> b;
        gp[a].push_back(b);
        gp[b].push_back(a);
    }


    ll u = bfs(1, n, gp).first;      // farthest node from an arbitrary start
    ll diameter = bfs(u, n, gp).second; // farthest distance from u

    cout << diameter << "\n";
}