/*
Functional Requirement:
1. Task management system should allow users to create, update and delete task.
2. Each Task should have title, description, due date, priority and status (e.g., pending, in progress, complete).
3. Users should be able to assign tasks to other users and set reminders for tasks.
4. The System should support searching and filtering tasks based on various criteria (e.g, priority, due date, assigned user);
5. User should be able to mark tasks as completed and view their task history.
6. The system should handle concurrent access to tasks and ensure data consistency.
7. The system should be extensible to accommodate future enhancements and new features.
*/


#include<bits/stdc++.h>
using namespace std;


class NotificationiObserver{
public:
    virtual ~NotificationiObserver(){}
    virtual void update(const string& message) = 0;
};

class UserTaskNotification: public NotificationiObserver{
private:
    string userId; 
public:
    UserTaskNotification(string id){
        this->userId = id;
    }

    string getUserId() const {
        return this->userId;
    }

    void update(const string& message) override{
        cout << "Notification for user " << userId << ": " << message << endl;
    }
};

class User{
private:
   string id;
   string email;
   string name;
public:
    User(string id, string name, string email){
        this->id = id;
        this->name = name;
        this->email = email;
    }

    string getId() const {
        return this->id;
    }

    string getName() const {
        return this->name;
    }

    string getEmail() const {
        return this->email;
    }
};

enum class TaskStatus{
    TODO,
    IN_PROGRESS,
    COMPLETE
};

enum class TaskPriority{
    LOW,
    MEDIUM,
    HIGH,
    URGENT
};

class Task{
private:
    static int taskCounter;
    string taskId;
    string title;
    string description;
    TaskStatus status;
    TaskPriority priority;
    time_t dueDate;
    time_t reminderDate;
    bool reminderSent;
    string assignTo;

    vector<string> comments;
    vector<TaskStatus> history;
    vector<NotificationiObserver*> observers;

public:
    Task(string title, string description, TaskPriority priority){
        this->taskId = "TASK " + to_string(++taskCounter);
        this->title = title;
        this->description = description;
        this->status = TaskStatus::TODO;
        this->priority = priority;
        this->dueDate = 0;
        this->reminderDate = 0;
        this->reminderSent = false;
        this->assignTo = "";
        this->history.push_back(TaskStatus::TODO);
    }

    string getTaskId() const {
        return this->taskId;
    }

    string getTitle() const {
        return this->title;
    }

    string getDescription() const {
        return this->description;
    }

    string getAssignedTo() const {
        return this->assignTo;
    }

    TaskStatus getStatus() const {
        return this->status;
    }

    TaskPriority getPriority() const {
        return this->priority;
    }

    time_t getDueDate() const {
        return this->dueDate;
    }

    time_t getReminderDate() const {
        return this->reminderDate;
    }

    bool isReminderSent() const {
        return this->reminderSent;
    }

    const vector<string>& getComments() const {
        return this->comments;
    }

    const vector<TaskStatus>& getHistory() const {
        return this->history;
    }

    void setTitle(string title) {
        this->title = title;
    }

    void setDescription(string description) {
        this->description = description;
    }

    void setPriority(TaskPriority priority) {
        this->priority = priority;
    }

    void setDueDate(time_t dueDate) {
        this->dueDate = dueDate;
    }

    void setReminder(time_t reminderDate) {
        this->reminderDate = reminderDate;
        this->reminderSent = false;
    }

    void setReminderSent(bool sent) {
        this->reminderSent = sent;
    }

    void setAssignedTo(string userId) {
        this->assignTo = userId;
    }

    void setStatus(TaskStatus status) {
        if(this->status != status){
            this->status = status;
            this->history.push_back(status);
        }
    }

    void addComment(string comment){
        this->comments.push_back(comment);
    }

    void addObserver(NotificationiObserver* observer){
        if(!observer) return;
        for(NotificationiObserver* obs : observers){
            if(obs == observer) return;
        }
        observers.push_back(observer);
    }

    void removeObserver(NotificationiObserver* observer){
        for(auto it = observers.begin(); it != observers.end(); ++it){
            if(*it == observer){
                observers.erase(it);
                return;
            }
        }
    }

    void notifyObservers(const string& message){
        for(NotificationiObserver* observer : observers){
            if(observer){
                observer->update(message);
            }
        }
    }
};

int Task::taskCounter = 0;

class TaskManager{
private:
    vector<Task*> tasks;
    vector<User*> users;
    unordered_map<string, NotificationiObserver*> userObservers;
    int taskIdCounter;
    int userIdCounter;
    mutable mutex mtx;

    static TaskManager* instance;
    static mutex instanceMtx;

    TaskManager(){
        taskIdCounter = 0;
        userIdCounter = 0;
    }

    Task* findTaskById(const string& taskId) const {
        for(Task* task : tasks){
            if(task->getTaskId() == taskId){
                return task;
            }
        }
        return nullptr;
    }

    User* findUserById(const string& userId) const {
        for(User* user : users){
            if(user->getId() == userId){
                return user;
            }
        }
        return nullptr;
    }

    NotificationiObserver* getOrCreateUserObserver(const string& userId){
        auto it = userObservers.find(userId);
        if(it != userObservers.end()){
            return it->second;
        }
        NotificationiObserver* observer = new UserTaskNotification(userId);
        userObservers[userId] = observer;
        return observer;
    }

public:
    TaskManager(const TaskManager&) = delete;
    TaskManager& operator=(const TaskManager&) = delete;

    static TaskManager* getInstance(){
        lock_guard<mutex> lock(instanceMtx);
        if(instance == NULL){
            instance = new TaskManager();
        }
        return instance;
    }

    User* createUser(const string& name, const string& email){
        lock_guard<mutex> lock(mtx);
        string userId = "USER " + to_string(++userIdCounter);
        User* user = new User(userId, name, email);
        users.push_back(user);
        getOrCreateUserObserver(userId);
        return user;
    }

    User* getUser(const string& userId) const {
        lock_guard<mutex> lock(mtx);
        return findUserById(userId);
    }

    Task* createTask(const string& title, const string& description, TaskPriority priority, time_t dueDate = 0){
        lock_guard<mutex> lock(mtx);
        Task* task = new Task(title, description, priority);
        if(dueDate != 0){
            task->setDueDate(dueDate);
        }
        taskIdCounter++;
        tasks.push_back(task);
        return task;
    }

    Task* getTask(const string& taskId) const {
        lock_guard<mutex> lock(mtx);
        return findTaskById(taskId);
    }

    bool updateTask(const string& taskId, const string& title, const string& description, TaskPriority priority, time_t dueDate){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task) return false;
        task->setTitle(title);
        task->setDescription(description);
        task->setPriority(priority);
        task->setDueDate(dueDate);
        return true;
    }

    bool removeTask(const string& taskId){
        lock_guard<mutex> lock(mtx);
        for(auto it = tasks.begin(); it != tasks.end(); ++it){
            if((*it)->getTaskId() == taskId){
                delete *it;
                tasks.erase(it);
                return true;
            }
        }
        return false;
    }

    bool assignTask(const string& taskId, const string& userId){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        User* user = findUserById(userId);
        if(!task || !user) return false;

        string prevUserId = task->getAssignedTo();
        if(!prevUserId.empty() && prevUserId != userId){
            auto prevIt = userObservers.find(prevUserId);
            if(prevIt != userObservers.end()){
                task->removeObserver(prevIt->second);
            }
        }

        task->setAssignedTo(userId);
        NotificationiObserver* userObserver = getOrCreateUserObserver(userId);
        task->addObserver(userObserver);
        task->notifyObservers("Task '" + task->getTitle() + "' (" + task->getTaskId() + ") has been assigned to " + user->getName());
        return true;
    }

    bool addTaskObserver(const string& taskId, NotificationiObserver* observer){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task || !observer) return false;
        task->addObserver(observer);
        return true;
    }

    bool removeTaskObserver(const string& taskId, NotificationiObserver* observer){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task || !observer) return false;
        task->removeObserver(observer);
        return true;
    }

    bool setTaskReminder(const string& taskId, time_t reminderDate){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task) return false;
        task->setReminder(reminderDate);
        return true;
    }

    bool sendReminder(const string& taskId){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task || task->getStatus() == TaskStatus::COMPLETE) return false;
        task->notifyObservers("Reminder: Task '" + task->getTitle() + "' (" + task->getTaskId() + ") is due!");
        task->setReminderSent(true);
        return true;
    }

    void checkAndSendReminders(){
        lock_guard<mutex> lock(mtx);
        time_t now = time(nullptr);
        for(Task* task : tasks){
            if(task->getReminderDate() != 0 &&
               !task->isReminderSent() &&
               task->getStatus() != TaskStatus::COMPLETE &&
               now >= task->getReminderDate()){
                task->notifyObservers("Reminder: Task '" + task->getTitle() + "' (" + task->getTaskId() + ") is due!");
                task->setReminderSent(true);
            }
        }
    }

    bool updateTaskStatus(const string& taskId, TaskStatus status){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task) return false;
        task->setStatus(status);
        return true;
    }

    bool markTaskCompleted(const string& taskId){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task) return false;
        task->setStatus(TaskStatus::COMPLETE);
        return true;
    }

    bool addTaskComment(const string& taskId, const string& comment){
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task) return false;
        task->addComment(comment);
        return true;
    }

    vector<TaskStatus> getTaskHistory(const string& taskId) const {
        lock_guard<mutex> lock(mtx);
        Task* task = findTaskById(taskId);
        if(!task) return {};
        return task->getHistory();
    }

    vector<Task*> searchTasks(const string& keyword) const {
        lock_guard<mutex> lock(mtx);
        vector<Task*> result;
        for(Task* task : tasks){
            if(task->getTitle().find(keyword) != string::npos ||
               task->getDescription().find(keyword) != string::npos){
                result.push_back(task);
            }
        }
        return result;
    }

    vector<Task*> filterTasks(const function<bool(const Task*)>& predicate) const {
        lock_guard<mutex> lock(mtx);
        vector<Task*> result;
        for(Task* task : tasks){
            if(predicate(task)){
                result.push_back(task);
            }
        }
        return result;
    }

    vector<Task*> filterByPriority(TaskPriority priority) const {
        return filterTasks([priority](const Task* task){
            return task->getPriority() == priority;
        });
    }

    vector<Task*> filterByStatus(TaskStatus status) const {
        return filterTasks([status](const Task* task){
            return task->getStatus() == status;
        });
    }

    vector<Task*> filterByAssignedUser(const string& userId) const {
        return filterTasks([&userId](const Task* task){
            return task->getAssignedTo() == userId;
        });
    }

    vector<Task*> filterByDueDate(time_t dueBefore) const {
        return filterTasks([dueBefore](const Task* task){
            return task->getDueDate() != 0 && task->getDueDate() <= dueBefore;
        });
    }

    vector<Task*> getAllTasks() const {
        lock_guard<mutex> lock(mtx);
        return tasks;
    }
};

TaskManager* TaskManager::instance = NULL;
mutex TaskManager::instanceMtx;