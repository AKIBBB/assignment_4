#include <bits/stdc++.h>
using namespace std;
int findCheapestPrice(int n,vector<vector<int>>&flights,int src,int dst,int k) {
    vector<vector<pair<int,int>>>graph(n);
    for (auto &f:flights){
        graph[f[0]].push_back({f[1],f[2]});
    }
    priority_queue<vector<int>,vector<vector<int>>,greater<vector<int>>>pq;
    pq.push({0,src,0});
    vector<vector<int>>dist(n,vector<int>(k+2,INT_MAX));
    dist[src][0]=0;
    while (!pq.empty()){
        auto cur=pq.top();
        pq.pop();
        int cost=cur[0];
        int node=cur[1];
        int stops=cur[2];
        if (node==dst){
            return cost;
        }
        if (stops<=k){
            for (auto &edge:graph[node])
            {
                int neighbor=edge.first;
                int price=edge.second;
                int newCost=cost+price;
                if (newCost<dist[neighbor][stops+1]){
                    dist[neighbor][stops+1]=newCost;
                    pq.push({newCost,neighbor,stops+1});
                }
            }
        }
    }

    return -1; 
}
int main(){
    int n=4;
    vector<vector<int>>flights={
        {0,1,100},{1,2,100},{2,0,100},{1,3,600},{2,3,200}
    };
    int src=0,dst=3,k=1;
    cout<<findCheapestPrice(n,flights,src,dst,k)<<endl;
}
