#include<bits/stdc++.h>
using namespace std;

class Board{
private:
    int boardSize;

public:
};

class BoardEntity{
private:
    int startPos;
    int endPos;
public:
    BoardEntity(int startPosition, int endPosition){
        startPos = this->startPosition;
        endPos = this->endPosition;
    }

    int getStart(){
        return startPos;
    }

    int endPos(){
        return endPos;
    }

    virtual void display() = 0;
    virtual string name() = 0;
    virtual ~BoardEntity(){};
};
class Snake: public BoardEntity{
public:
    Snake(int start, int end): BoardEntity(start, end){
        if(end >= start){
            cout << "Invalid snake! End must be less than start." << endl;
        }
    }
    void display(): override{
        cout<<"Snake "<<startPos<<" "<<endPos<<endl;
    }

    string name(): override{
        return "SNAKE";
    }
};

class Ladder{
public:
    Ladder(int start, int end): BoardEntity(start, end){
        if(end >= start){
            cout << "Invalid Ladder! End must be less than start." << endl;
        }
    }
    void display(): override{
        cout<<"Ladder "<<startPos<<" "<<endPos<<endl;
    }

    string name(): override{
        return "Ladder";
    }
};

class Dice{
private:
    int faces;
public:
    Dice(int f){
        faces = this->f;
        srand(time(0));
    }

    int roll(){
        return (rand() % faces) + 1;
    }
};

class Player{

};

//observer design pattern
class IObserver{
public:
    virtual void update() = 0;
    virtual ~IObserver(){};
};

class SnakeAndLadderConsoleNotifier: public IObserver{
public:
    void update(string msg) override{
        cout << "[NOTIFICATION] " << msg << endl;
    }
};

class BoardSetupStrategy{
public:
    virtual void setupBoard(Board*board) = 0;
    virtual ~BoardSetupStrategy(){};
};

class RandomBoardSetupStrategy: public BoardSetupStrategy{

};

class CustomCountBoardSetupStrategy: public BoardSetupStrategy{

};

class StandardBoardSetupStrategy: public BoardSetupStrategy{

};

class SnakeAndLadderRules {
public:
    virtual void isValidMove(int start, int end, int boardSize) = 0;
    virtual int calculatePosition(int currentPosition, int diceValue, Board* board) = 0;
    virtual bool checkWinCondition(int position, int boardSize) = 0;
    virtual ~SnakeAndLadderRules(){};
};

class StandardSnakeAndLadderRules : public SnakeAndLadderRules{
public:
    bool isValidMove(int currentPos, int diceValue, int boardSize) override {
        return (currentPos + diceValue) <= boardSize;
    }

    int calculatePosition(int pos, int diceValue, Board* board){
        int newPos = currentPos + diceValue;
        BoardEntity* entity = board->getStart(newPos);
        if(entity != nullptr){
            return entity->getEnd();
        }
        return newPos;
    }

    bool checkWinCondition(int position, int boardSize) override{
        return position == boardSize
    }
}

class Game{
private:
    Board* board;
    Dice* dice;
    dequeue<*Player> players;
    vector<*IObserver> observers;
    SnakeAndLadderRules* rule;
    bool gameOver;
public:

};

int main(){

    return 0;
}