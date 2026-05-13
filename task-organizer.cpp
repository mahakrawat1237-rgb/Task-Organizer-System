#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Task {
    int id;
    string description;
    int completed;
};

Task tasks[100];
int taskCount = 0;

// Load tasks from file
void loadTasks() {
    ifstream file("tasks.txt");

    while (file >> tasks[taskCount].id) {
        file.ignore();

        getline(file, tasks[taskCount].description);

        file >> tasks[taskCount].completed;
        file.ignore();

        taskCount++;
    }

    file.close();
}

// Save tasks to file
void saveTasks() {
    ofstream file("tasks.txt");

    for (int i = 0; i < taskCount; i++) {
        file << tasks[i].id << endl;
        file << tasks[i].description << endl;
        file << tasks[i].completed << endl;
    }

    file.close();
}

// Add Task
void addTask() {
    cout << "Enter Task ID: ";
    cin >> tasks[taskCount].id;

    cin.ignore();

    cout << "Enter Task Description: ";
    getline(cin, tasks[taskCount].description);

    tasks[taskCount].completed = 0;

    taskCount++;

    saveTasks();

    cout << "Task Added Successfully.\n";
}

// View Tasks
void viewTasks() {
    if (taskCount == 0) {
        cout << "No Tasks Available.\n";
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        cout << "\nID: " << tasks[i].id;
        cout << "\nTask: " << tasks[i].description;

        if (tasks[i].completed == 1)
            cout << "\nStatus: Completed";
        else
            cout << "\nStatus: Pending";

        cout << "\n-------------------\n";
    }
}

// Update Task
void updateTask() {
    int id;

    cout << "Enter Task ID to Update: ";
    cin >> id;

    cin.ignore();

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].id == id) {
            cout << "Enter New Description: ";
            getline(cin, tasks[i].description);

            saveTasks();

            cout << "Task Updated Successfully.\n";
            return;
        }
    }

    cout << "Task Not Found.\n";
}

// Delete Task
void deleteTask() {
    int id;

    cout << "Enter Task ID to Delete: ";
    cin >> id;

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].id == id) {

            for (int j = i; j < taskCount - 1; j++) {
                tasks[j] = tasks[j + 1];
            }

            taskCount--;

            saveTasks();

            cout << "Task Deleted Successfully.\n";
            return;
        }
    }

    cout << "Task Not Found.\n";
}

// Complete Task
void completeTask() {
    int id;

    cout << "Enter Task ID to Mark Completed: ";
    cin >> id;

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].id == id) {
            tasks[i].completed = 1;

            saveTasks();

            cout << "Task Marked as Completed.\n";
            return;
        }
    }

    cout << "Task Not Found.\n";
}

int main() {
    int choice;

    loadTasks();

    do {
        cout << "\n===== TASK ORGANIZER SYSTEM =====\n";

        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Update Task\n";
        cout << "4. Delete Task\n";
        cout << "5. Mark Task as Completed\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addTask();
                break;

            case 2:
                viewTasks();
                break;

            case 3:
                updateTask();
                break;

            case 4:
                deleteTask();
                break;

            case 5:
                completeTask();
                break;

            case 6:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice.\n";
        }

    } while (choice != 6);

    return 0;
}