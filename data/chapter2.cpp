// Problem statement:

// A city has 7 locations connected through roads. An AI navigation system must find a route from the starting location A (Source) to G (Goal).

// Implement the following algorithms using C++:
// 1. Depth First Search (DFS)
// 2. Breadth First Search (BFS)
// 3. Depth Limited Search (DLS)
// 4. Iterative Deepening Depth First Search (IDDFS)

#include<bits/stdc++.h>
using namespace std;

void dfs(vector<vector<int>>& adj, vector<bool>& visited, int start, vector<int>& result, 
int goal, bool &isfound){
    result.push_back(start);
    visited[start] = true;
    
    if(start == goal){
        isfound = true;
        return;
    }
    
    for(int i=0;i<adj[start].size();i++){
        int neigh = adj[start][i];
        
        if(visited[neigh] == false){
            dfs(adj, visited, neigh, result,goal, isfound);
            
            if(isfound){
                return;
            }
        }
    }
}

void bfs(vector<vector<int>>& adj, vector<bool>& visited, vector<int>& result, 
int start,int goal, bool& isfound){
    queue<int> q;
    q.push(start);
    visited[start] = true;
    
    while(!q.empty()){
        int node = q.front();
        q.pop();
        result.push_back(node);
        
        if(goal == node){
            isfound = true;
            break;
        }
        
        for(int i=0;i<adj[node].size();i++){
            if(visited[adj[node][i]] == false){
                q.push(adj[node][i]);
                visited[adj[node][i]] = true;
            }
        }
    }
}

void dls(vector<vector<int>>& adj, vector<bool>& visited, int start, vector<int>& result, 
int goal, bool &isfound, int limit, int Currdepth){
    result.push_back(start);
    visited[start] = true;
    
    if(start == goal){
        isfound = true;
        return;
    }
    
    if(Currdepth >= limit){
        return;
    }
    
    for(int i=0;i<adj[start].size();i++){
        int neigh = adj[start][i];
        
        if(visited[neigh] == false){
            dls(adj, visited, neigh, result,goal, isfound, limit, Currdepth+1);
            
            if(isfound){
                return;
            }
        }
    }
}


void iddfs(vector<vector<int>>& adj, int start, int goal,
           int maxDepth, vector<int>& result, bool &isfound) {

    int limit = 0;

    while(limit <= maxDepth) {

        vector<bool> visited(adj.size(), false);
        result.clear();
        isfound = false;

        dls(adj, visited, start, result, goal,
            isfound, limit, 0);

        if(isfound) {
            cout << "Goal Found at depth: " << limit << endl;
            return;
        }

        limit++;
    }

    cout << "Goal not found!" << endl;
}


int main(){

    vector<vector<int>> adj = {
        {1, 2},
        {0, 3, 4},
        {0, 5, 6},
        {1},
        {1, 5},
        {2, 4},
        {2}
    };
    
    int start = 0;
    int goal = 6;
    
    map<int, char> mpp = {
        {0, 'A'}, {1, 'B'}, {2, 'C'},
        {3, 'D'}, {4, 'E'}, {5, 'F'}, {6, 'G'}
    };

    // DFS
    bool isfound = false;
    vector<bool> visited(adj.size(), false);
    vector<int> result;

    dfs(adj, visited, start, result, goal, isfound);

    cout << "\nDFS Traversal: ";

    for(int n : result){
        cout << mpp[n] << " -> ";
    }

    if(isfound)
        cout << "Goal Found!";
    else
        cout << "Goal not found.";

    cout << endl;

    // BFS
    isfound = false;
    fill(visited.begin(), visited.end(), false);
    result.clear();

    bfs(adj, visited, result, start, goal, isfound);

    cout << "\nBFS Traversal: ";

    for(int n : result){
        cout << mpp[n] << " -> ";
    }

    if(isfound)
        cout << "Goal Found!";
    else
        cout << "Goal not found.";

    cout << endl;
    
    //DLS
    isfound = false;
    fill(visited.begin(), visited.end(), false);
    result.clear();
    
    int limit = 1;
    dls(adj, visited, start, result, goal, isfound,limit, 0);
    
    cout << "\nDLS Traversal: ";

    for(int n : result){
        cout << mpp[n] << " -> ";
    }

    if(isfound)
        cout << "Goal Found!";
    else
        cout << "Goal not found.";

    cout << endl;
 
    // IDDFS
    isfound = false;
    result.clear();
    
    int maxDepth = 6;
    
    cout << "\nIDDFS Traversal:" << endl;
    
    iddfs(adj, start, goal, maxDepth, result, isfound);
    
    cout << endl;

    return 0;
}
