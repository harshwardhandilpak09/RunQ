#include<bits/stdc++.h>
using namespace std;

void aStar(vector<vector<pair<int, int>>>& adj, 
map<int,int>& heuristic, vector<int>& result,bool& isfound,int start,int goal){
    
    priority_queue<pair<int, int>, vector<pair<int, int>>,
    greater<pair<int, int>>> pq;
    
    vector<int> cost(adj.size(), INT_MAX);
    vector<int> parent(adj.size(), -1);
    
    cost[start] = 0;
    pq.push({heuristic[start], start});
    
    while(!pq.empty()){
        int curr = pq.top().second;
        int currf = pq.top().first;
        pq.pop();
        
        if(curr == goal){
            isfound = true;
            break;
        }
        
        for(int i=0;i<adj[curr].size();i++){
            int neigh = adj[curr][i].first;
            int edgeCost = adj[curr][i].second;
            
            int newCost = cost[curr] + edgeCost;
            
            if(newCost < cost[neigh]){
                cost[neigh] = newCost;
                parent[neigh] = curr;
                
                int fCost = newCost + heuristic[neigh];
                
                pq.push({fCost, neigh});
            }
            
        }
    }
    
    
    if(isfound){
        int curr = goal;
        
        while(curr != -1){
            result.push_back(curr);
            curr = parent[curr];
        }
        
        reverse(result.begin(), result.end());
    }
}


int main(){
    
    vector<vector<pair<int,int>>> adj = {
        {{1, 4}, {4, 2}},
        {{0, 4}, {2, 3}},
        {{1, 3}, {3, 2}},
        {{2, 2}, {5, 3}},
        {{0, 2}, {5, 5}},
        {{4, 5}, {3, 3}}
    };

    map<int,int> heuristic = {
        {0, 7}, {1, 5}, {2, 2},
        {3, 0}, {4, 6}, {5, 3}
    };
    
    
    int start = 0;
    int goal = 3;
    
    vector<int> result;
    bool isfound = false;
    
    aStar(adj, heuristic, result, isfound, start, goal);
    
    if(isfound){
        cout<<"a* traversal"<<endl;
        
        for(int n: result){
            cout<< char(n + 'A') << "->";
        }
        cout<<endl;
        cout<<"Goal Reached";
    }else{
        cout<<"Goal Not Reached!";
    }
    
    
    
    return 0;
    
}