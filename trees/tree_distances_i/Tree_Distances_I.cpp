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

pair<ll, vector<ll>> bfs(ll src, ll n, vector<vector<ll>>& gp) {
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
    return {far, dist};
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


    auto bfsOf1 = bfs(1, n, gp);
    ll A = bfsOf1.first;

    auto bfsOfA = bfs(A, n, gp);
    vector<ll> dstA = bfsOfA.second;
    ll B = bfsOfA.first;
    
    auto bfsOfB = bfs(B, n, gp);
    vector<ll> dstB = bfsOfB.second;

    for(int i = 1; i < n+1; i++){
        cout << max(dstA[i], dstB[i]) << " ";
    }

    cout << endl;

}