
#include<bits/stdc++.h>
using namespace std;
class PaymentProcessor{
public:
    virtual void pay(double amount) = 0;
    virtual ~PaymentProcessor(){}
};

class Razorpay{
public: 
    void makePayment(int amount){
        cout<<"Payment done using Razorpay and payment is: "<<amount<<endl;
    }
};

//make an adapter class which will implement the PaymentProcessor interface and use Razorpay class to make payment

class RazorpayAdapter: public PaymentProcessor{
private: 
    Razorpay* razorpay;
public:
    RazorpayAdapter(Razorpay* r){
        this->razorpay = r;
    }

    void pay(double amount) override{
        razorpay->makePayment(amount);
    }
};

int main(){

    Razorpay* razorpay = new Razorpay();
    PaymentProcessor* paymentProcessor = new RazorpayAdapter(razorpay);

    paymentProcessor->pay(500.0);
    return 0;   
}