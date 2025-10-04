#include<bits/stdc++.h>
using namespace std;
int main(){
    vector<vector<int>> edges={{0,1},{1,2}};
    vector<int>patience={0,2,1};
    int n=patience.size();
    vector<vector<int>> adj(n);
    for(auto &e:edges){
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    vector<int>dis(n,-1);
    queue<int>q;
    q.push(0);
    dis[0]=0;
    while (!q.empty())
    {
        int x=q.front();
        q.pop();
        for(auto i:adj[x]){
            if(dis[i]== -1){
                dis[i]=dis[x]+1;
                q.push(i);
            }
        }
    }
    int net_idle=0;
    for(int i=0;i<n;i++){
        int d=dis[i];
        int round_time=2*d;
        int last_sent=0;
        if(patience[i]<round_time){
            last_sent=((round_time-1)/patience[i]*patience[i]);
        }
        int last_arive=last_sent+round_time;
        net_idle=max(net_idle,last_arive);
    }
    cout<<net_idle+1;
}