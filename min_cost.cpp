#include <bits/stdc++.h>
using namespace std;
int min_cost(vector<vector<int>>&grid){
    int m=grid.size();
    int n=grid[0].size();
    int dx[4]={0,0,1,-1};
    int dy[4]={1,-1,0,0};
    vector<vector<int>>dis(m,vector<int>(n,INT_MAX));
    deque<pair<int,int>>dq;
    dis[0][0]=0;
    dq.push_front(make_pair(0,0));
    while (!dq.empty())
    {
        pair<int,int>cur=dq.front();
        dq.pop_front();
        int x=cur.first;
        int y=cur.second;
        for(int i=0;i<4;i++){
            int newX=x+dx[i];
            int newY=y+dy[i];
            if(newX<0||newY<0||newX>=m||newY>=n){
                continue;
            }
            int cost=(grid[x][y]==i+1)?0:1;
            if(dis[x][y]+cost<dis[newX][newY]){
                dis[newX][newY]=dis[x][y]+cost;
                if(cost==0){
                    dq.push_front(make_pair(newX,newY));
                }
                else{
                    dq.push_back(make_pair(newX,newY));
                }
            }
        }
    }
    return dis[m-1][n-1];
    
}
int main(){
    int m,n;
    cin>>m>>n;
    vector<vector<int>>grid(m,vector<int>(n));
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            cin>>grid[i][j];
        }
    }
    cout<<min_cost(grid);
}