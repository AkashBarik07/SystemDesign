#include<bits/stdc++.h>
using namespace std;

//interface
class CacheStorage{
public:
    virtual string get(string key) = 0;
    virtual void put(string key, string value) = 0;
    virtual void remove(string key) = 0;
    virtual bool isFullCapacity() = 0;
    virtual ~CacheStorage(){}
};

class CacheEvictionStrategy{
public:
    virtual string evictKey() = 0; //this evict key will be removed
    virtual void evictKeyRule(string key) = 0;//this will handle the removing logic of a evict key
    virtual ~CacheEvictionStrategy(){}
};

class LRUCacheEvictionStrategy : public CacheEvictionStrategy {
private:
    unordered_map<string, list<string>::iterator> existingkeys;
    list<string> accessOrderList; //list is a c++ STL which is built in internally as a doubly linked list

public:
    string evictKey() override {
        string key = accessOrderList.front();

        accessOrderList.pop_front();
        existingkeys.erase(key);

        return key;
    }

    void evictKeyRule(string key) override {
        if (existingkeys.find(key) != existingkeys.end()) {
            accessOrderList.erase(existingkeys[key]);
        }

        accessOrderList.push_back(key);

        existingkeys[key] = prev(accessOrderList.end());
    }
};


class InMemoryCacheStorage : public CacheStorage {
private:
    int Capacity;
    unordered_map<string, string> mp;

public:
    InMemoryCacheStorage(int capacity) {
        this->Capacity = capacity;
    }

    string get(string key) override {
        if (mp.find(key) != mp.end()) {
            return mp[key];
        }
        return "";
    }

    void put(string key, string value) override {
        mp[key] = value;
    }

    void remove(string key) override {
        mp.erase(key);
    }

    bool isFullCapacity() override {
        return mp.size() == Capacity;
    }
};


//At the very first write this class then implement other classes
class Cache{
private:
    CacheStorage* storage;
    CacheEvictionStrategy* evictionStrategy;

public:
    Cache(CacheStorage* storage, CacheEvictionStrategy* evictionStrategy) {
        this->storage = storage;
        this->evictionStrategy = evictionStrategy;
    }

    //if we do get the order will be changed changed
    string get(string key){
        string value = storage->get(key);

        if(value != ""){
            evictionStrategy->evictKeyRule(key);//Order part will handle this
        }

        return value;
    }

    void put(string key, string value){
        //If capacity is allready full find which key needs to be removed and remove it
        if(storage->isFullCapacity() && storage->get(key) == ""){
            string keyToBeRemoved = evictionStrategy->evictKey();
            storage->remove(keyToBeRemoved);
        }
        storage->put(key, value);
        evictionStrategy->evictKeyRule(key); //check if the element is already present or not inside it
    }
};

int main() {
    int capacity = 3;

    CacheStorage* storage = new InMemoryCacheStorage(capacity);
    CacheEvictionStrategy* evictionStrategy = new LRUCacheEvictionStrategy();

    Cache cache(storage, evictionStrategy);

    cache.put("1", "Apple");
    cache.put("2", "Banana");
    cache.put("3", "Cherry");
    cache.put("4", "Date");

    cout << "Should be none: " << cache.get("1") << endl;
    cout << cache.get("4") << endl;

    return 0;
}