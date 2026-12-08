#include<bits/stdc++.h>
using namespace std;

bool diffColorThenNeigh(vector<int>& assignments, vector<vector<int>>& adj,int curr, int currColor){
    for(int i=0;i<adj[curr].size();i++){
        int neigh = adj[curr][i];
        
        if(assignments[neigh] == currColor){
            return false;
        }
    }
    return true;
}

void solveMap(vector<int>& assignments, vector<vector<int>>& adj,
int totalAssigned, int curr, int totalRegions, int totalColors, bool& isfound){
    
    if(totalAssigned== totalRegions){
        isfound = true;
        return;
    }
    
    for(int i=1;i<=totalColors;i++){
        if(diffColorThenNeigh(assignments, adj, curr, i)){
            assignments[curr] = i;
            totalAssigned++;
            
            solveMap(assignments, adj, totalAssigned, curr + 1, totalRegions, totalColors, isfound);
            
            if(isfound) return;
            
            assignments[curr] = -1;
            totalAssigned--;
        }
    }
}

int main(){
    int totalRegions= 4;
    int totalColors = 3;
    
    vector<int> assignments(totalRegions,-1);
    //A = 0, B = 1, C = 2, D = 3.
    vector<vector<int>> adj = {
        {1, 2},
        {0,3},
        {0, 3},
        {1, 2},
    };
    
    // each vertex must have diff color then its neighbour.
    bool isfound = false;
    int totalAssigned = 0;
    
    solveMap(assignments, adj, totalAssigned, 0, totalRegions, totalColors, isfound);
    
    if(isfound){
        for(int i=0;i<assignments.size();i++){
            cout<<"Vertex "<<i<<" -> "<<"Color: "<<assignments[i]<<endl; 
        }
    }
    
    return 0;
}