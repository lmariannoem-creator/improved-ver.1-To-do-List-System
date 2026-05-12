#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>

using namespace std;

// Define Task class
class Task {
private:
    string name; // Task name
    string description; // Task description
    string dueDate; // Task due date
    bool completed; // Task completion status

public:
    // Constructor to initialize a task
    Task(const string& name, const string& description,
         const string& dueDate)
        : name(name)
        , description(description)
        , dueDate(dueDate)
        , completed(false)
    {
    }

    // Getter for task name
    string getName() const { return name; }

    // Getter for task description
    string getDescription() const { return description; }

    // Getter for task due date
    string getDueDate() const { return dueDate; }

    // Getter for task completion status
    bool isCompleted() const { return completed; }

    // Setter for task name
    void setName(const string& name) { this->name = name; }

    // Setter for task description
    void setDescription(const string& description)
    {
        this->description = description;
    }

    // Setter for task due date
    void setDueDate(const string& dueDate)
    {
        this->dueDate = dueDate;
    }

    // Mark the task as completed
    void markCompleted() { completed = true; }

    // Check if the task is due (due date is today or past)
    bool isDue() const
    {
        if (completed) return false;
        
        // Get current date
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char currentDate[11];
        strftime(currentDate, sizeof(currentDate), "%Y-%m-%d", ltm);
        
        // Compare dates (simple string comparison for YYYY-MM-DD format)
        return dueDate <= string(currentDate);
    }

    // Check if the task is due soon (within 3 days)
    bool isDueSoon() const
    {
        if (completed) return false;
        
        // Get current date
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char todayStr[11];
        strftime(todayStr, sizeof(todayStr), "%Y-%m-%d", ltm);
        
        // Calculate date 3 days from now
        tm future = *ltm;
        future.tm_mday += 3;
        mktime(&future);
        char futureStr[11];
        strftime(futureStr, sizeof(futureStr), "%Y-%m-%0d", &future);
        
        return dueDate >= string(todayStr) && dueDate <= string(futureStr);
    }

    // Display task details
    void displayTask() const
    {
        cout << name << " ("
             << (completed ? "Completed" : "Pending")
             << ") - Due: " << dueDate << endl
             << "   Description: " << description << endl;
    }
};

// Define ToDoList class
class ToDoList {
private:
    vector<Task> tasks; // List of tasks

public:
    // Constructor
    ToDoList() {
        loadTasks();
    }

    // Save tasks to file
    void saveTasks() {
        ofstream file("tasks.txt");
        if (file.is_open()) {
            for (const auto& task : tasks) {
                file << task.getName() << "|" << task.getDescription() << "|" << task.getDueDate() << "|" << task.isCompleted() << endl;
            }
            file.close();
        }
    }

    // Load tasks from file
    void loadTasks() {
        ifstream file("tasks.txt");
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);
                size_t pos3 = line.find('|', pos2 + 1);
                if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
                    string name = line.substr(0, pos1);
                    string desc = line.substr(pos1 + 1, pos2 - pos1 - 1);
                    string date = line.substr(pos2 + 1, pos3 - pos2 - 1);
                    bool completed = line.substr(pos3 + 1) == "1";
                    Task task(name, desc, date);
                    if (completed) task.markCompleted();
                    tasks.push_back(task);
                }
            }
            file.close();
        }
    }
    // Display the menu
    void displayMenu()
    {
        cout
            << "\n---------- To-Do List Menu -----------\n";
        cout << "1. Add Task\n";
        cout << "2. Delete Task\n";
        cout << "3. Display Tasks\n";
        cout << "4. Mark Task as Completed\n";
        cout << "5. Edit Task\n";
        cout << "6. Check Due Tasks\n";
        cout << "7. Check Reminders\n";
        cout << "8. Exit\n";
        cout << "-----------------------------------------"
                "\n";
    }

    // Add a new task
    void addTask()
    {
        string name, description, dueDate;
        cout << "Enter task name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter task description: ";
        getline(cin, description);
        cout << "Enter task due date";
        getline(cin, dueDate);

        tasks.emplace_back(name, description, dueDate);
        saveTasks();
        cout << "Task added successfully!" << endl;
    }

    // Delete a task
    void deleteTask()
    {
        if (tasks.empty()) {
            cout << "No tasks to delete!" << endl;
            return;
        }
        cout << "Tasks:" << endl;
        for (int i = 0; i < tasks.size(); ++i) {
            cout << i + 1 << ". " << tasks[i].getName()
                 << endl;
        }
        cout << "Enter the task number to delete: ";
        int taskNumber;
        cin >> taskNumber;
        if (taskNumber >= 1 && taskNumber <= tasks.size()) {
            tasks.erase(tasks.begin() + taskNumber - 1);
            saveTasks();
            cout << "Task deleted successfully!" << endl;
        }
        else {
            cout << "Invalid task number!" << endl;
        }
    }

    // Display all tasks
    void displayTasks()
    {
        if (tasks.empty()) {
            cout << "No tasks to display!" << endl;
            return;
        }
        cout << "Tasks:" << endl;
        for (int i = 0; i < tasks.size(); ++i) {
            cout << i + 1 << ". ";
            tasks[i].displayTask();
        }
    }

    // Mark a task as completed
    void markTaskCompleted()
    {
        if (tasks.empty()) {
            cout << "No tasks to mark as completed!"
                 << endl;
            return;
        }
        cout << "Tasks:" << endl;
        for (int i = 0; i < tasks.size(); ++i) {
            cout << i + 1 << ". " << tasks[i].getName()
                 << endl;
        }
        cout << "Enter the task number to mark as "
                "completed: ";
        int taskNumber;
        cin >> taskNumber;
        if (taskNumber >= 1 && taskNumber <= tasks.size()) {
            tasks[taskNumber - 1].markCompleted();
            saveTasks();
            cout << "Task marked as completed!" << endl;
        }
        else {
            cout << "Invalid task number!" << endl;
        }
    }

    // Edit a task
    void editTask()
    {
        if (tasks.empty()) {
            cout << "No tasks to edit!" << endl;
            return;
        }
        cout << "Tasks:" << endl;
        for (int i = 0; i < tasks.size(); ++i) {
            cout << i + 1 << ". " << tasks[i].getName()
                 << endl;
        }
        cout << "Enter the task number to edit: ";
        int taskNumber;
        cin >> taskNumber;
        if (taskNumber >= 1 && taskNumber <= tasks.size()) {
            Task& task = tasks[taskNumber - 1];
            string name, description, dueDate;
            cout << "Enter new task name (current: "
                 << task.getName() << "): ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter new task description (current: "
                 << task.getDescription() << "): ";
            getline(cin, description);
            cout << "Enter new task due date (current: "
                 << task.getDueDate() << "): ";
            getline(cin, dueDate);

            task.setName(name);
            task.setDescription(description);
            task.setDueDate(dueDate);
            saveTasks();
            cout << "Task updated successfully!" << endl;
        }
        else {
            cout << "Invalid task number!" << endl;
        }
    }

    // Check due tasks
    void checkDueTasks()
    {
        cout << "Missed Tasks:" << endl;
        bool hasDue = false;
        for (const auto& task : tasks) {
            if (task.isDue()) {
                task.displayTask();
                hasDue = true;
            }
        }
        if (!hasDue) {
            cout << "No missed tasks." << endl;
        }
    }

    // Check reminders
    void checkReminders()
    {
        cout << "Upcoming Reminders:" << endl;
        bool hasRem = false;
        for (const auto& task : tasks) {
            if (task.isDueSoon() && !task.isDue()) {
                task.displayTask();
                hasRem = true;
            }
        }
        if (!hasRem) {
            cout << "No upcoming reminders." << endl;
        }
    }

    // Run the to-do list application
    void run()
    {
        int choice;
        do {
            displayMenu();
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                deleteTask();
                break;
            case 3:
                displayTasks();
                break;
            case 4:
                markTaskCompleted();
                break;
            case 5:
                editTask();
                break;
            case 6: 
                checkDueTasks();
                break;
            case 7:
                checkReminders();
                break;
            case 8:
                cout << "Exiting program. Bye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again!"
                     << endl;
            }
        } while (choice != 8);
    }
};

// Main function
int main()
{
    // Create a ToDoList object and run the application
    ToDoList toDoList;
    toDoList.run();
    return 0;
}