

#include <iostream>
#include<vector>
#include <stack>
using namespace std;
class TaskM {
private:
    std::vector<std::string>tasks;
public:
    void add_task(std::string task) {
        tasks.push_back(task);
    }
    void delete_task(std::string task) {
        auto iterator = find(tasks.begin(), tasks.end(), task);
        tasks.erase(iterator);
    }
    void show_tasks() {
        for (auto i : tasks) {
            cout << i << endl;
        }
    }
};

class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual void show() = 0;
    virtual ~Command() = default;

};
class AddTaskCom : public Command {
private:
    TaskM* manager;
    std::string task;
public:
    AddTaskCom(TaskM *obj,const std::string & task) {
        manager = obj;
        this->task = task;

    }
    void execute() override {
        manager->add_task(task);
    }
    void undo() override {
        manager->delete_task(task);
    }
    void show()override {
        manager->show_tasks();
    }
};
class ComManeger {
private:
    std::stack<std::shared_ptr<Command>>undoS;
    std::stack<std::shared_ptr<Command>>redoS;
public:
    void executeCom(std::shared_ptr<Command>command) {
        command->execute();
        undoS.push(command);
    }
    void undo() {
        if (undoS.empty()) {
            return;
        }
        auto lastCommand = undoS.top();
        undoS.pop();

        lastCommand->undo();
        redoS.push(lastCommand);
    }
};
int main()
{
    TaskM space;
    ComManeger maneger;

    maneger.executeCom(make_shared<AddTaskCom>(space, "task1"));
    maneger.executeCom(make_shared<AddTaskCom>(space, "task2"));
    maneger.executeCom(make_shared<AddTaskCom>(space, "task3"));

    maneger.undo();
}

