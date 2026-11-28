Strongly connected if the elements can visited from any one. Only works in directed graphs

### Algorithm
1. Sort the edges according to the finishing time
2. Reverse the graph
3. Do a DFS

### Approach
- Doing a DFS and then storing the results in a stack

```cpp
#include <iostream>
#include<vector>
#include<map>
#include <climits>
#include<algorithm>
#include <queue>
#include<stack>

#define ll long long
using namespace std;

void dfs(ll nd, vector<vector<ll>>& gp, vector<bool>& vis, stack<ll> &st){
    vis[nd] = 1;
    for(ll x : gp[nd]){
        if(vis[x]) continue;
        dfs(x, gp, vis, st);
    }
    st.push(nd);
}

int main(){
    ll n, m;
    cin >> n >> m;

    vector<vector<ll>> gp(n+1), reversedGp(n+1);
    for(ll i = 0; i < m; i++){
        ll a, b;
        cin >> a >> b;

        gp[a].push_back(b);
        reversedGp[b].push_back(a);
    }

    vector<bool> vis(n+1);
    stack<ll> st;
    for(ll i = 1; i < n+1; i++){
        if(!vis[i]) dfs(i, gp, vis, st);
    }

    vector<bool> vis1(n+1);
    vector<ll> ans(n+1);
    ll cnt = 0;

    while(!st.empty()){
        ll x = st.top(); st.pop();
        if(vis1[x]) continue;

        queue<ll> q;
        vis1[x] = 1;
        q.push(x);
        cnt ++;
        ans[x] = cnt;
        while(!q.empty()){
            ll f = q.front(); q.pop();

            for(ll y : reversedGp[f]){
                if(vis1[y]) continue;
                q.push(y);
                vis1[y] = 1;
                ans[y] = cnt;
            }
        }
    }

    cout << cnt << endl;
    for(ll i = 1; i < n+1; i++) cout << ans[i] << " ";
    cout << endl;
}
```

