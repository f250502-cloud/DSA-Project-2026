#include <iostream>
#include "src/GameEngine.h"
using namespace std;

int main(){
    while(true){
        cout<<"\n======= MAYDAY-404 =======\n1. New Game\n2. View Leaderboard\n3. About\n4. Rules\n5. Exit\nChoice: ";
        int choice;
        if(!(cin>>choice))
        {   cin.clear();
            cin.ignore(10000,'\n');
            continue;  }
        if(choice==1)
        {   GameEngine game;
            game.run();   }
        else if(choice==2)
        {
            LeaderBoard board;
            board.displayLeaderboard();
        }
        else if(choice==3)
            cout<<"MayDay-404: Air Traffic Control data structures simulation.\n";
        else if(choice==4)
             cout<<"Survive 30 ticks. Starting credibility: 100. Wrong commands cost 5.\n";
        else if(choice==5)
             break;
        else 
             cout<<"Invalid option.\n";
    }
    system("pause");
    return 0;
}
