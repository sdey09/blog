#include <iostream>
#include<vector>
#include<map>
#include <climits>
#include<algorithm>
#include <queue>

#define ll long long
using namespace std;

int dfs(vector<vector<ll>>& childs, ll x, vector<ll>& ans){
    ll cnt = 0;
    for(ll y : childs[x]){
        cnt += 1 + dfs(childs, y, ans);
    }
    ans[x] = cnt;
    return cnt;
}

int main(){
    ll n;
    cin >> n;

    vector<vector<ll>> childs(n+1);
    for(ll i = 1; i < n+1; i++){
        if(i == 1) continue;
        ll child = i, boss;
        cin >> boss;
        childs[boss].push_back(child);
    }

    vector<ll> ans(n+1);
    dfs(childs, 1, ans);
    for(ll i = 1; i < n+1; i++) cout << ans[i] << " ";
    cout << endl;
}