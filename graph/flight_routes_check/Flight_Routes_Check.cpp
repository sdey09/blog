#include <iostream>
#include<vector>
#include<map>
#include <climits>
#include<algorithm>
#include <queue>

#define ll long long
using namespace std;

vector<bool> getTheVis(vector<vector<ll>>& gp, ll n){
    vector<bool> vis(n+1, 0);

    queue<ll> q;
    q.push(1);
    vis[1] = 1;

    while(!q.empty()){
        ll f = q.front(); q.pop();

        for(ll x : gp[f]){
            if(vis[x]) continue;
            q.push(x);
            vis[x] = 1;
        }
    }

    return vis;
}


int main(){
    ll n, m;
    cin >> n >> m;
    vector<vector<ll>> gp1(n+1), gp2(n+1);

    for(ll i = 0; i < m; i++){
        ll a, b; cin >> a >> b;
        gp1[a].push_back(b);
        gp2[b].push_back(a);
    }

   vector<bool> vis1 = getTheVis(gp1, n);
   vector<bool> vis2 = getTheVis(gp2, n);

   bool forwardFail = 0;

   ll bad = -1;
   for(int i = 1; i < n+1; i++){
        if(!vis1[i]){
            bad = i;
            forwardFail = 1; 
            break;
        }

        if(!vis2[i]){
            bad = i;
            break;
        }
   }

   if(bad == -1) cout << "YES" << endl;
   else{
        cout << "NO" << endl;
        if(forwardFail){
            cout << 1 << " " << bad << endl;
        }else{
            cout << bad << " " << 1 << endl;
        }
   }
}