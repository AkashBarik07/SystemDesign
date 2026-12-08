#include<bits/std++.h>
using namespace std;


class Split{
private:
    string userId;
    double amount;
};

class SplitStrategy{
public:
    virtual void calculateSplit(double totalAmount, vector<string>& userIds, const vector<double>& values = {}) = 0;
};

class ExactSplit: public SplitStrategy{
public:
    vector<Split> calculateSplit(double totalAmount, const vector<string>& userIds, const vector<double>& values = {}) override{
        vector<Split> splits; 
        for(int i = 0; i < userIds.size(); i++){
            splits.push_back(Split(userIds[i], values[i]));
        }  
        return splits;
    }    

};

class PercentSplit: public SplitStrategy{
public:
    vector<Split> calculateSplit(double totalAmount, const vector<string>& userIds, const vector<double>& values = {}) override{
        vector<Split> splits;
        for(int i = 0; i < userIds.size(); i++){
            double amount = (totalAmount* values[i])/100.0;
            splits.push_back(Split(userIds[i], amount));
        }
    }
    return splits;
};

class EqualSplit: public SplitStrategy{
public:
    vector<Split> calculateSplit(double totalAmount, const vector<string>& userIds, const vector<double>& values = {}) override{
        vector<Split> splits;
        double amountPerUser = totalAmount/userIds.size();
        for(const string& userId: userIds){
            splits.push_back(Split(userId, amountPerUser));
        }
        return splits;
    }
};

enum class SplitType{
    EQUAL,
    EXACT,
    PERCENT
};

//factory for split starategy
class SplitFactory{
public:
    static SplitStragety* getSplitStrategy(splitType type){
        switch(type){
            case SplitType::EQUAL:
                return new EqualSplit();
            case SplitType::EXACT:
                return new ExactSplit();
            case SplitType::PERCENT:
                return new PercentageSplit();
            default 
                return new EqualSplit();
        }
    }
};



int main(){

    return 0;
}