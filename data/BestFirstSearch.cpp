
#include<bits/stdc++.h>
using namespace std;

void bestFirstSearch(vector<vector<int>>& adj,
                     map<int,int>& heuristic,
                     int start, int goal,
                     vector<int>& result,
                     bool& isfound) {

    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> pq;

    int n = adj.size();
    vector<bool> visited(n, false);

    pq.push({heuristic[start], start});
    visited[start] = true;

    while(!pq.empty()) {

        int curr = pq.top().second;
        pq.pop();

        result.push_back(curr);

        if(curr == goal) {
            isfound = true;
            return;
        }

        for(int i = 0; i < adj[curr].size(); i++) {

            int neigh = adj[curr][i];

            if(!visited[neigh]) {

                pq.push({heuristic[neigh], neigh});
                visited[neigh] = true;
            }
        }
    }
}

int main() {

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

    bestFirstSearch(adj, heuristic, start, goal, result, isfound);

    cout << "GBFS Traversal: ";

    for(int n : result) {
        cout << char(n + 'A') << " -> ";
    }

    if(isfound)
        cout << "Goal Reached!";
    else
        cout << "Goal Not Found!";

    return 0;
}
