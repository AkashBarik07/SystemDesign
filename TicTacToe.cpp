#include<bits/stdc++.h>
using namespace std;


class Board{
private:
    vector<vector<Symbol*>> grid;
    int size;
    Symbol* emptyCell;
public:
    bool isEmptyCell(int row, int col){

    }

    void placeMark(int row, int col, Symbol* mark){

    }

    Symbol* getCell(){

    }
    void display(){

    }
};

class Symbol{
private:
    char mark;
public:
    Symbol(char m){
        mark = m;
    }    

    char getMark(){
        return mark;
    }
};

//strategy
class TicTacToeRules{
public:
    virtual bool isValidMove(int row, int col, Board* board) = 0;
    virtual bool checkWin() = 0;
    virtual bool checkDraw() = 0;
    virtual ~TicTacToeRules();
};

//concrete class 
class StandardTicTacToeRules: public TicTacToeRules {
public:
    bool isValidMove(int row, int col, Board* board) override{

    }
    bool checkWin(Board* board, Symbol* sym) override{ //here i think with help of player as a params i can check

    }

    bool checkDraw(Board* board) override{

    }
};



class TicTacToePlayer{
private:
    int playerId;
    string playerName;
    Symbol* symbol;
    int score;
public:
    TicTacToePlayer(int playerId, string name, Symbol*s){
        playerId = this->playerId;
        playerName = this->name;
        symbol = this->s;
        score = 0;
    }

    string getName(){
        return name;
    }
    string getSymbol(){
        return symbol;
    }
    int getScore(){
        return score;
    }
    void incrementScore(){
        score++;
    }
    ~TicTacToePlayer(){
        delete symbol;
    }
};

class IObserver{
public:
    virtual void update() = 0;
    virtual ~IObserver(){}
};

class ConsoleNotifier: public IObserver{
public:
    void update(string& message) override{
        cout << "[Notification] " << message << endl;
    }
};

class TicTacToeGame{
private:
    Board* board;
    dequeue<*TicTacToePlayer> players;
    TicTacToeRule* rule;
    vector<*IObserver> observers;
    bool isGameOver;
public:
    TicTacToeGame(int boardSize){
        board = new Board(boardSize);
        rules = new StandardTicTacToeRules();
        gameOver = false;
    }

    void addPlayer(TicTacToePlayer* player){
        players.push_back(player);
    }

    void addObserver(IObserver* observer){
        Observers.push_back(observer);
    }

    void notify(string msg){
        for(auto observer: observers){
            observer->update(msg);
        }
    }

    void play(){
        if(players.size() < 2){
            cout<<"At least 2 player need to start the game "<<endl;
            return;
        }

        notify("Game started😎😍😎");

        while(!gameOver){
            board -> display();
            TicTacToePlayer* currentPlayer = player.front();
            cout << currentPlayer->getName() << " (" << currentPlayer->getSymbol()->getMark() << ") - Enter row and column: ";

            int row, col;
            cin>>row>>col;
            
            if(rules->isValidMove(board, row, col)){
                board->placeMark(row, col, currentPlayer->getSymbol());
                for(auto player: players){
                    if(player !== currentPlayer){
                        notify(currentPlayer->getName() + " played (" + to_string(row) + "," + to_string(col) + ")");
                    }
                }

                if(rules->checkwin(board, currentPlayer->getSymbol())){
                    board->display();
                    cout << currentPlayer->getName() << " wins!" << endl;
                    currentPlayer->incrementScore();
                    notify(currentPlayer->getName() + " wins!");
                    gameOver = true;
                }
                else if(rules->checkDrawCondition(board)){
                    board->display();
                    cout << "It's a draw!" << endl;
                    notify("Game is Draw!");
                    gameOver = true;
                }
                player.pop_front();
                player.push_back(currentPlayer);
            }
            else {
                cout << "Invalid move! Try again." << endl;
            }

        }

    }
};

enum GameType{
    STANDARD
    MEDIUM
    HARD
};

class TicTacToeFactory{
public:
    static TicTacToeGame*createGame(GameType* type, int boardSize){
        if(GameType::STANDARD == type){
            return new TicTacToeGame(boardSize);//let's suppose sizeof 3
        }
        if(GameType::MEDIUM == type){
            return new TicTacToeGame(boardSize);//let's suppose size of 4
        }
        return nullptr;
    }
};


int main(){

    return 0;
}