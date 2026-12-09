#include<bits/stdc++.h>
using namespace std;

class Node{
public:
    string key;
    string value;
    Node* prev;
    Node* next;

    Node(string key, string value) {
        this->key = key;
        this->value = value;
        this->prev = nullptr;
        this->next = nullptr;
    }
};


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
    unordered_map<string, Node*> existingkeys;
    Node* head;
    Node* tail;

    void insertAtEnd(Node* node){
        if(head == nullptr){
            head = node;
            tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    void deleteNode(Node* node) {
        if (node == nullptr) return;

        if (node == head) {
            head = node->next;
        }

        if (node == tail) {
            tail = node->prev;
        }

        if (node->prev != nullptr) {
            node->prev->next = node->next;
        }

        if (node->next != nullptr) {
            node->next->prev = node->prev;
        }

        node->prev = nullptr;
        node->next = nullptr;
    }
public:
    LRUCacheEvictionStrategy() {
        head = nullptr;
        tail = nullptr;
    }
    string evictKey() override {

        Node* nodeToEvict = head;
        string key = nodeToEvict->key;
        deleteNode(nodeToEvict);
        existingkeys.erase(key);
        existingkeys.erase(key);
        
        delete nodeToEvict; // Free the memory of the evicted node
        return key;
    }

    void evictKeyRule(string key) override {
        auto it = existingkeys.find(key);
        if (it != existingkeys.end()) {
            Node* existingNode = it->second;
            deleteNode(existingNode);
            delete existingNode;
        }

        Node* newNode = new Node(key, "");
        insertAtEnd(newNode);
        existingkeys[key] = newNode;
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