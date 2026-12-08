#include<bits/stdc++.h>
using namespace std;

void solveCsp(vector<int>& assignments, 
int totalSubject, int totalSlots, vector<bool>& usedSlots, bool &isfound, int curr){
    
    if(curr == totalSubject){
        isfound = true;
        return;
    }
    
    for(int i=1;i<=totalSlots;i++){
        if(!usedSlots[i]){
            
            assignments[curr] = i;
            usedSlots[i] = true;
            
            solveCsp(assignments, totalSubject, totalSlots, usedSlots, isfound, curr + 1);
            
            if(isfound) return;
            
            assignments[curr] = 0;
            usedSlots[i] = false;
        }
    }
    
}
int main(){
    
    int totalSubject = 3;
    int totalSlots = 3;
    
    vector<int> assignments(totalSubject, 0);
    
    vector<bool> usedSlots(totalSlots+1, false);
    
    bool isfound = false;
    
    solveCsp(assignments, totalSubject, totalSlots, usedSlots, isfound, 0);
    
    if(isfound){
        for(int i=0;i<totalSubject;i++){
            cout<<"Subjects "<< i+1 <<" = Slot "<<assignments[i]<<endl;
        }
    }else{
        cout<<"Allocation not possible!"<<endl;
    }
    
    return 0;
}