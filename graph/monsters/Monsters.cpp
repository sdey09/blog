#include <iostream>
#include<vector>
#include<map>
#include <climits>
#include<algorithm>
#include <queue>


using namespace std;
typedef long long ll;

int R, C;
vector<string> grid;
vector<vector<int>> monsterDist, myDist;
vector<vector<char>> parentDir; // direction taken to REACH this cell from 'A' BFS

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};
char moveChar[] = {'U', 'D', 'L', 'R'};

bool inBounds(int r, int c){
    return r >= 0 && r < R && c >= 0 && c < C;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> R >> C;
    grid.resize(R);
    for(int i = 0; i < R; i++) cin >> grid[i];

    monsterDist.assign(R, vector<int>(C, INT_MAX));
    myDist.assign(R, vector<int>(C, INT_MAX));
    parentDir.assign(R, vector<char>(C, 0));

    int startR = -1, startC = -1;
    queue<pair<int,int>> monsterQ;

    for(int i = 0; i < R; i++){
        for(int j = 0; j < C; j++){
            if(grid[i][j] == 'A'){
                startR = i; startC = j;
            } else if(grid[i][j] == 'M'){
                monsterDist[i][j] = 0;
                monsterQ.push({i, j});
            }
        }
    }

    // Multi-source BFS: distance from nearest monster to every cell
    while(!monsterQ.empty()){
        auto [r, c] = monsterQ.front(); monsterQ.pop();
        for(int d = 0; d < 4; d++){
            int nr = r + dr[d], nc = c + dc[d];
            if(!inBounds(nr, nc)) continue;
            if(grid[nr][nc] == '#') continue;
            if(monsterDist[nr][nc] != INT_MAX) continue;
            monsterDist[nr][nc] = monsterDist[r][c] + 1;
            monsterQ.push({nr, nc});
        }
    }

    // BFS from your start
    queue<pair<int,int>> myQ;
    myDist[startR][startC] = 0;
    myQ.push({startR, startC});

    while(!myQ.empty()){
        auto [r, c] = myQ.front(); myQ.pop();
        for(int d = 0; d < 4; d++){
            int nr = r + dr[d], nc = c + dc[d];
            if(!inBounds(nr, nc)) continue;
            if(grid[nr][nc] == '#') continue;
            if(myDist[nr][nc] != INT_MAX) continue;
            // only safe to step here if you strictly beat every monster to it
            if(myDist[r][c] + 1 >= monsterDist[nr][nc]) continue;
            myDist[nr][nc] = myDist[r][c] + 1;
            parentDir[nr][nc] = moveChar[d];
            myQ.push({nr, nc});
        }
    }

    // Look for a reachable, safe boundary cell
    int targetR = -1, targetC = -1;
    for(int i = 0; i < R && targetR == -1; i++){
        for(int j = 0; j < C; j++){
            bool isBoundary = (i == 0 || i == R-1 || j == 0 || j == C-1);
            if(isBoundary && myDist[i][j] != INT_MAX){
                targetR = i; targetC = j;
                break;
            }
        }
    }

    if(targetR == -1){
        cout << "NO\n";
        return 0;
    }

    // Reconstruct path by walking backward from target to start
    string path = "";
    int r = targetR, c = targetC;
    while(r != startR || c != startC){
        char mv = parentDir[r][c];
        path += mv;
        // reverse the move to step back to the parent cell
        for(int d = 0; d < 4; d++){
            if(moveChar[d] == mv){
                r -= dr[d];
                c -= dc[d];
                break;
            }
        }
    }
    reverse(path.begin(), path.end());

    cout << "YES\n";
    cout << path.size() << "\n";
    cout << path << "\n";

    return 0;
}