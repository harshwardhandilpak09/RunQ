#include<bits/stdc++.h>
using namespace std;

void hillClimb(vector<vector<int>>& adj,
                  map<int, int>& heuristic,
                  int start, int goal,
                  vector<int>& result,
                  bool &isfound, bool& isStuck) {
                      
    int curr = start;
    
    while(true){
        result.push_back(curr);
        
        if(curr == goal){
            isfound = true;
            return;
        }
        
        int best = -1;
        int bestH = heuristic[curr];
        
        for(int i=0;i<adj[curr].size();i++){
            int neigh = adj[curr][i];
            
            if(heuristic[neigh] > bestH){
                best = neigh;
                bestH = heuristic[neigh];
            }
        }
        
        if(best == -1){
        //random-neighbour escape strategy
        int randomIndex = rand() % adj[curr].size();
        best = adj[curr][randomIndex];
    
        cout << "\nRandomly selected: " << char(best + 'A');
        }
        
        curr = best;
    }
                      
                      
}

int main(){
    vector<vector<int>> adj = {
        {1, 4},       // A
        {0, 2},       // B
        {1, 3},       // C
        {2, 5},       // D
        {0, 5},       // E
        {4, 3}        // F
    };
    
     map<int, int> heuristic = {
        {0, 2},
        {1, 5},
        {2, 8},
        {3, 10},
        {4, 5},
        {5, 7}
    };
    
    int start = 0;
    int goal = 3;
    
    vector<int> result;
    bool isfound = false;
    
    bool isStuck = false;
    
    hillClimb(adj, heuristic, start, goal, result, isfound, isStuck);
    
    if(!isStuck){
        cout<<"Final Path:";
    
    for(int n : result){
        cout<< char(n + 'A')<<"->";
    }
    
    if(isfound){
        cout<<"Goal Reached";
    }
    }else{
        cout<<"Reached Local Maxima!";
    }

    
    return 0;
}