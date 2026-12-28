#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string GREEN = "\033[32m";
const string BRIGHT_GREEN = "\033[92m";
const string RED = "\033[31m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[33m";
const string MAGENTA = "\033[35m";
const string RESET = "\033[0m";
const string CLEAR = "\033[2J\033[H";
const string BOLD = "\033[1m";

struct Task {
    string text;
    bool done;
    int priority;
    string category;
    string deadline; // YYYY-MM-DD or empty
};

vector<Task> tasks;
const string FILE_NAME = "todo.json";

void setupConsole() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
    SetConsoleOutputCP(CP_UTF8);
#endif
}

string todayString() {
    time_t now = time(0);
    tm* t = localtime(&now);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", t);
    return string(buf);
}

void loadTasks() {
    ifstream f(FILE_NAME);
    if (!f.is_open()) return;

    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;

        vector<string> parts;
        string part;
        stringstream ss(line);
        while (getline(ss, part, '|')) parts.push_back(part);
        if (parts.size() < 5) continue;

        Task t;
        t.done = (parts[0] == "1");
        t.priority = stoi(parts[1]);
        t.category = parts[2];
        t.deadline = parts[3];
        t.text = parts[4];
        tasks.push_back(t);
    }
    f.close();
}

void saveTasks() {
    ofstream f(FILE_NAME);
    for (const Task& t : tasks) {
        f << (t.done ? "1" : "0") << "|" << t.priority << "|" << t.category << "|" << t.deadline << "|" << t.text << endl;
    }
    f.close();
}

string priorityLabel(int p) {
    if (p == 2) return "[!]";
    if (p == 1) return "[ ]";
    return "[.]";
}

string priorityColor(int p) {
    if (p == 2) return RED;
    if (p == 1) return YELLOW;
    return GREEN;
}

bool isOverdue(const Task& t) {
    return !t.deadline.empty() && t.deadline < todayString();
}

bool isToday(const Task& t) {
    return t.deadline == todayString();
}

void printProgress() {
    if (tasks.empty()) return;
    int done = 0;
    for (const Task& t : tasks) if (t.done) done++;
    int percent = done * 100 / tasks.size();

    cout << CYAN << "Progress: [" << RESET;
    int width = 30;
    int filled = width * percent / 100;
    for (int i = 0; i < width; ++i) {
        if (i < filled) cout << BRIGHT_GREEN << "#" << RESET;
        else cout << " ";
    }
    cout << "] " << percent << "% (" << done << "/" << tasks.size() << ")" << endl;
}

void listTasks(const string& filter = "") {
    if (tasks.empty()) {
        cout << YELLOW << "No tasks yet. Use 'add <text> [!high|!low] [#category] [@YYYY-MM-DD]'." << RESET << endl;
        return;
    }

    vector<Task> filtered;
    for (const Task& t : tasks) {
        if (filter.empty()) {
            filtered.push_back(t);
        } else if (filter == "done" && t.done) {
            filtered.push_back(t);
        } else if (filter == "todo" && !t.done) {
            filtered.push_back(t);
        } else if (filter == "today" && isToday(t)) {
            filtered.push_back(t);
        } else if (filter == "overdue" && isOverdue(t)) {
            filtered.push_back(t);
        } else if (filter == "!high" && t.priority == 2) {
            filtered.push_back(t);
        } else if (filter == "!low" && t.priority == 0) {
            filtered.push_back(t);
        } else if (!filter.empty() && filter[0] == '#' && t.category == filter.substr(1)) {
            filtered.push_back(t);
        }
    }

    if (filtered.empty()) {
        cout << YELLOW << "No tasks matching filter: " << filter << RESET << endl;
        return;
    }

    stable_sort(filtered.begin(), filtered.end(), [](const Task& a, const Task& b) {
        return a.priority > b.priority;
    });

    cout << BOLD << "Your tasks" << (filter.empty() ? "" : " (" + filter + ")") << ":" << RESET << endl;
    for (size_t i = 0; i < filtered.size(); ++i) {
        cout << (i + 1) << ". ";
        cout << priorityColor(filtered[i].priority) << priorityLabel(filtered[i].priority) << RESET << " ";

        if (filtered[i].done) {
            cout << BRIGHT_GREEN << "[x] " << RESET << "\033[9m" << filtered[i].text << RESET;
        } else {
            cout << "[ ] " << filtered[i].text;
        }

        if (!filtered[i].category.empty()) {
            cout << " " << MAGENTA << "#" << filtered[i].category << RESET;
        }
        if (!filtered[i].deadline.empty()) {
            cout << " " << (isOverdue(filtered[i]) ? RED : CYAN) << "@" << filtered[i].deadline << RESET;
        }
        cout << endl;
    }
    printProgress();
}

void addTask(const string& input) {
    if (input.empty()) {
        cout << RED << "Usage: add <text> [!high|!low] [#category] [@YYYY-MM-DD]" << RESET << endl;
        return;
    }

    string text = input;
    int priority = 1;
    string category = "";
    string deadline = "";

    size_t pos = text.find("!");
    if (pos != string::npos) {
        string tag = text.substr(pos + 1);
        size_t end = tag.find(' ');
        if (end != string::npos) tag = tag.substr(0, end);
        if (tag == "high" || tag == "h") priority = 2;
        else if (tag == "low" || tag == "l") priority = 0;
        text.erase(pos, tag.length() + 2);
    }

    pos = text.find("#");
    if (pos != string::npos) {
        category = text.substr(pos + 1);
        size_t end = category.find(' ');
        if (end != string::npos) category = category.substr(0, end);
        text.erase(pos, category.length() + 2);
    }

    pos = text.find("@");
    if (pos != string::npos) {
        deadline = text.substr(pos + 1);
        size_t end = deadline.find(' ');
        if (end != string::npos) deadline = deadline.substr(0, end);
        text.erase(pos, deadline.length() + 2);
    }

    while (!text.empty() && text.back() == ' ') text.pop_back();

    if (text.empty()) {
        cout << RED << "Task text is empty." << RESET << endl;
        return;
    }

    tasks.push_back({text, false, priority, category, deadline});
    saveTasks();
    cout << BRIGHT_GREEN << "Added: " << text << RESET << " " << priorityColor(priority) << priorityLabel(priority) << RESET;
    if (!category.empty()) cout << " " << MAGENTA << "#" << category << RESET;
    if (!deadline.empty()) cout << " " << CYAN << "@" << deadline << RESET;
    cout << endl;
}

void doneTask(int index) {
    if (index < 1 || index > (int)tasks.size()) {
        cout << RED << "Invalid task number." << RESET << endl;
        return;
    }
    tasks[index - 1].done = true;
    saveTasks();
    cout << BRIGHT_GREEN << "Done: " << tasks[index - 1].text << RESET << endl;
}

void deleteTask(int index) {
    if (index < 1 || index > (int)tasks.size()) {
        cout << RED << "Invalid task number." << RESET << endl;
        return;
    }
    cout << YELLOW << "Deleted: " << tasks[index - 1].text << RESET << endl;
    tasks.erase(tasks.begin() + index - 1);
    saveTasks();
}

void clearTasks() {
    tasks.clear();
    saveTasks();
    cout << YELLOW << "All tasks cleared." << RESET << endl;
}

void showHelp() {
    cout << YELLOW << "Commands:" << RESET << endl;
    cout << GREEN << "  add <text> [!high|!low] [#category] [@YYYY-MM-DD] - add task" << RESET << endl;
    cout << GREEN << "  list [filter] - show tasks" << RESET << endl;
    cout << GREEN << "     filters: #category, !high, !low, done, todo, today, overdue" << RESET << endl;
    cout << GREEN << "  done <n>    - mark task n as done" << RESET << endl;
    cout << GREEN << "  del <n>     - delete task n" << RESET << endl;
    cout << GREEN << "  clear       - clear all tasks" << RESET << endl;
    cout << GREEN << "  help        - show this help" << RESET << endl;
    cout << GREEN << "  exit        - exit" << RESET << endl;
}

int main() {
    setupConsole();
    loadTasks();

    cout << CLEAR << BOLD << GREEN << "=== TODO TERMINAL ===" << RESET << endl;
    cout << YELLOW << "Type 'help' for commands." << RESET << endl << endl;

    string input;
    while (true) {
        cout << CYAN << "todo> " << RESET;
        getline(cin, input);

        if (input.empty()) continue;

        string cmd = input;
        string arg = "";
        size_t space = input.find(' ');
        if (space != string::npos) {
            cmd = input.substr(0, space);
            arg = input.substr(space + 1);
        }

        if (cmd == "add") {
            addTask(arg);
        } else if (cmd == "list") {
            listTasks(arg);
        } else if (cmd == "done") {
            try { doneTask(stoi(arg)); } catch (...) { cout << RED << "Invalid number." << RESET << endl; }
        } else if (cmd == "del") {
            try { deleteTask(stoi(arg)); } catch (...) { cout << RED << "Invalid number." << RESET << endl; }
        } else if (cmd == "clear") {
            clearTasks();
        } else if (cmd == "help") {
            showHelp();
        } else if (cmd == "exit") {
            break;
        } else {
            cout << RED << "Unknown command: " << cmd << RESET << endl;
        }
    }

    return 0;
}