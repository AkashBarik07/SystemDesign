#include<bits/stdc++.h>
using namespace std;

class MenuItem{
private:
    static int nextItemId;
    int itemId;
    string name;
    double price;
    float rating;
public:
    MenuItem(const string& name, double price, float rating){
        this->itemId = nextItemId++;
        this->name = name;
        this->price = price;
        this->rating = rating;
    }
    int getItemId() const{
        return itemId;
    }
    string getName() const{
        return name;
    }
    void setName(string& n){
        name = n;
    }
    void setPrice(double p){
        price = p;
    }
    double getPrice() const{
        return price;
    }
    void setRating(float r){
        rating = r;
    }
    float getRating() const{
        return rating;
    }
}

class Restaurant{
private:    
    static int nextRestaurantId;
    int restaurantId;
    string name;
    string address;
    string location;
    vector<MenuItem*> menu;

public:
    Restaurant(const string& name, const string& address, const string& location){
        this->restaurantId = nextRestaurantId++;
        this->name = name;
        this->address = address;
        this->location = location;
    }
    int getRestaurantId() const{
        return restaurantId;
    }
    string getName() const{
        return name;
    }
    void setName(string& n){
        name = n;
    }
    void setAddress(string& add){
        address = add;
    }
    string getAddress() const{
        return address;
    }
    void setLocation(string& loc){
        location = loc;
    }
    string getLocation() const{
        return location;
    }
};
int Restaurant::nextRestaurantId = 0;

class Cart{
private:
    vector<MenuItem*> items;
public:
    void addItem(MenuItem* item){
        items.push_back(item);
    }
    void removeItem(MenuItem* item){
        auto it = find(items.begin(), items.end(), item);
        if(it != items.end()){
            items.erase(it);
        }
    }
    vector<MenuItem*> getItems() const{
        return items;
    }
};


class User{
private:
    int userId;
    string name;
    string address;
    Cart* cart;

public:
    User(int userId, const string& name, const string& address){
        this->userId = userId;
        this->name = name;
        this->address = address;
        cart = new Cart();
    }
    ~User(){
        delete cart;
    }
    string getName() const{
        return name;
    }
    void setName(string& n){
        name = n;
    }

    void setAddress(string& add){
        address = add;
    }
    string getAddress() const{
        return address;
    }
    Cart* getCart() const{
        return cart;
    }
};

//this is a singleton class that manages all the restaurants in the system
class RestaurantManager{
private:
    vector<Restaurant*> restaurants;
    static RestaurantManager* instance;
    RestaurantManager() {}
public:
    static RestaurantManager* getInstance(){
        if(instance == NULL){
            instance = new RestaurantManager();
        }
        return instance;
    }:

    void addRestaurant(Restaurant* r){
        restaurants.push_back(r);
    }

    //search by location
    vector<Restaurant*> searchByLocation(string& location){
        vector<Restaurant*> result;
        transform(location.begin(), location.end(), location.begin(), ::toLower);
        for(auto it: restaurants){
            string loc = it -> getLocation();
            transform(loc.begin(), loc.end(), loc.begin(), ::toLower);
            if(it->getLocation() == location){
                result.push_back(it);
            }
        }
        return result;
    }
};

RestaurantManager* RestaurantManager::instance = NULL;

class Order{
protected:
    static int nextOrderId;
    int orderId;
    User* user;
    Restaurant* restaurant;
    vector<MenuItem> items;
    double total;
    string scheduled;
public:
    Order(){
        user = nullptr;
        restaurant = nullptr;
        total = 0.0;
        scheduled = "";
        orderId = ++nextOrderId;
    }

    virtual string getOrderType() const = 0;

    int getOrderId() const{
        return orderId;
    }

    void setUser(User* u){
        user = u;
    }

    User* getUser() const{
        return user;
    }
    void setRestaurant(Restaurant* r){
        restaurant = r;
    }
    Restaurant* getRestaurant() const {
        return restaurant;
    }
    void setItems(vector<MenuItem>& it){
        items = it;
        total = 0;
        for(auto i: items){
            total += i.getPrice();
        }
    }

    void setScheduled(const string& s){
        scheduled = s;
    }
    string getScheduled() const{
        return scheduled;
    }
    double getTotal() const{
        return total;
    }
    void setTotal(double t){
        total = t;
    }
};

int Order::nextOrderId = 0;

class DeliveryOrder: public Order{
private:
    string deliveryAddress;
public:
    DeliveryOrder(const string& address){
        deliveryAddress = address;
    }
    string getDeliveryAddress() const{
        return deliveryAddress;
    }
    void setDeliveryAddress(const string& address){
        deliveryAddress = address;
    }
    string getOrderType() const override{
        return "Delivery";
    }
};  

class PickupOrder: public Order{
private:
    string restaurantAddress;
public:
    PickupOrder(const string& address){
        restaurantAddress = address;
    }
    string getRestaurantAddress() const{
        return deliveryAddress;
    }
    void setRestaurantAddress(const string& address){
        rstaurantAddress = address;
    }
    string getOrderType() const override{
        return "Restaurant Pickup";
    }
};  


//singleton class that manages all the orders in the system
class OrderManager{
private:
    vector<Order*> orders;
    static OrderManager* instance;
    OrderManager() {}
public:
    static OrderManager* getInstance(){
        if(instance == NULL){
            instance = new OrderManager();
        }
        return instance;
    }

    void addOrder(Order* o){
        orders.push_back(o);
    }

    vector<Order*> getOrdersByUser(User* u){
        for(auto it: orders){
            cout<<order->getOrderType()<<" Order for "<<order->getUser()->getName()<<" at "<<order->getScheduled()<<endl;
        }
        return result;
    }
}

class OrderFactory{
pubilc:
    virtual Order* createOrder(User* u, Cart* cart, Restaurant* r, vector<MenuItem>& items, double totalCost, const string& orderType) = 0;
    virtual ~OrderFactory() {}
};

class NewOrderFactory: public OrderFactory{
public:
    Order* createOrder(User* u, Cart* cart, Restaurant* r, vector<MenuItem>& items, double totalCost, const string& orderType) override{
        Order* order = nullptr;
        if(orderType == "Delivery"){
            order = new DeliveryOrder(u->getAddress());
        }else if(orderType == "Restaurant Pickup"){
            order = new PickupOrder(r->getAddress());
        }
        if(order != nullptr){
            order->setUser(u);
            order->setRestaurant(r);
            order->setItems(items);
            order->setTotal(totalCost);
            OrderManager::getInstance()->addOrder(order);
        }
        return order;
    }
};

class ScheduledOrderFactory: public OrderFactory{
public:
    Order* createOrder(User* u, Cart* cart, Restaurant* r, vector<MenuItem>& items, double totalCost, const string& orderType) override{
        Order* order = nullptr;
        if(orderType == "Delivery"){
            order = new DeliveryOrder(u->getAddress());
        }else if(orderType == "Restaurant Pickup"){
            order = new PickupOrder(r->getAddress());
        }
        if(order != nullptr){
            order->setUser(u);
            order->setRestaurant(r);
            order->setItems(items);
            order->setTotal(totalCost);
            //schedule the order for later
            string scheduledTime;
            cout<<"Enter scheduled time for the order: ";
            cin>>scheduledTime;
            order->setScheduled(scheduledTime);
            OrderManager::getInstance()->addOrder(order);
        }
        return order;
    }
};