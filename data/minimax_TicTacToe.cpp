#include<bits/stdc++.h>
using namespace std;

char board[3][3] = {
    {'-', '-', '-'},
    {'-', '-', '-'},
    {'-', '-', '-'}
};

void printBoard(){
    int num = 1;
    
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j] == '-'){
                cout<<num<<" ";
               
            }else{
                cout<<board[i][j]<<" ";
            }
             num++;
        }
        
        cout<<endl;
    }
    cout<<endl;
}

int checkWinner(){
    //O win = -10
    //X win = +10
    
    for(int i=0;i<3;i++){
        //row
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]){
            if(board[i][0] == 'X') return 10;
            if(board[i][0] == 'O') return -10;
        }
        
        //col
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i]){
            if(board[0][i] == 'X') return 10;
            if(board[0][i] == 'O') return -10;
        }
        
       
    }
    
     //diagonal 1 
         if(board[0][0] == board[1][1] && board[1][1] == board[2][2]){
            if(board[0][0] == 'X') return 10;
            if(board[0][0] == 'O') return -10;
        }
        
         if(board[0][2] == board[1][1] && board[1][1] == board[2][0]){
            if(board[0][2] == 'X') return 10;
            if(board[0][2] == 'O') return -10;
        }
        
    return 0;
}

bool isFull(){
    int empty = 0;
    
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j] == '-'){
                empty++;
            }
        }
    }
    
    return empty == 0? true : false;
}


int minimax(bool isMax){
    //stop when 2 condition
    
    //1. someone wins
    int score = checkWinner();
    if(score != 0) return score;
    
    //2.if isFull
    if(isFull()) return 0;
    
    
    if(isMax == true){
        int best = -1000;
        
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j] == '-'){
                    board[i][j] = 'X';
                    
                    best = max(best, minimax(false));
                    
                    board[i][j] = '-';
                }
            }
        }
        
        return best;
    }else if(isMax == false){
        int best = 1000;
        
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j] == '-'){
                    board[i][j] = 'O';
                    
                    best = min(best, minimax(true));
                    board[i][j] = '-';
                }
            }
        }
        
        return best;
    }
}

void computerMoves()
{
    int best = -1000;
    int row = -1;
    int col = -1;
    
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j] == '-'){
                board[i][j] = 'X';
                
                int score = minimax(false);
                
                board[i][j] = '-';
                
                //if equal score, consider the first one encountered!
                if(score > best){
                    best = score;
                    row = i;
                    col = j;
                }
            }
        }
    }
    
    board[row][col] = 'X';

    cout << "Computer played: " << row * 3 + col + 1 << endl;
}


int main(){
    cout<<"===TIC - TAC - TOE GAME==="<<endl;
    
    cout<<"Computer - X"<<endl;
    cout<<"You - O"<<endl;
    
    
    while(true){
        printBoard();
        
        int choice;
        
        //Human Move
        cout<<"Enter ur choice(1-9):";
        cin>>choice;
        
        if(choice < 1 || choice > 9){
            cout<<"Invalid choice!";
            continue;
        }
        
        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;
        
        if(board[row][col] != '-') {
            cout << "Cell already occupied! Try again.\n";
            continue;
        }
        board[row][col] = 'O';
        
        //Check if human wins
        if(checkWinner() == -10){
            printBoard();
            cout<<"Congratulations, You Won!"<<endl;
            break;
        }
        
        if(isFull()){
            printBoard();
            cout<<"Game Draw!"<<endl;
            break;
        }
        
        //computer Move
        computerMoves();
        
        if(checkWinner() == 10){
            cout<<"Computer won!"<<endl;
            continue;
        }
        
        if(isFull()){
            printBoard();
            cout<<"Game Draw!"<<endl;
            break;
        }
        
    }
    return 0;
}








