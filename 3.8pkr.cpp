#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

enum Access { READ, WRITE, FORBIDDEN };

struct FileInfo {
    string name;
    double size;
    string date;
    Access access;
};

struct DNode {
    FileInfo data;
    DNode* next;
    DNode* prev;
};

struct SNode {
    FileInfo data;
    SNode* next;
};

double getSafeDouble(string message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value) {
            return value;
        }
        else {
            cout << "Error! Please enter a numeric value (e.g., 12.5 or 100)." << endl;
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        }
    }
}

int getSafeInt(string message, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        else {
            cout << "Error! Please enter an integer between " << minVal << " and " << maxVal << "." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void appendDNode(DNode*& head, FileInfo info) {
    DNode* newNode = new DNode{ info, nullptr, nullptr };
    if (!head) {
        head = newNode;
        return;
    }
    DNode* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

void printDoubly(DNode* head) {
    cout << "\n=== INPUT DOUBLY LINKED LIST ===\n";
    DNode* temp = head;
    while (temp) {
        string accStr = (temp->data.access == READ) ? "Read" :
            (temp->data.access == WRITE) ? "Write" : "Forbidden";
        cout << "File: " << left << setw(12) << temp->data.name
            << " | Size: " << setw(7) << temp->data.size << " KB"
            << " | Date: " << setw(11) << temp->data.date
            << " | Access: " << accStr << endl;
        temp = temp->next;
    }
}

void printSingly(SNode* head) {
    cout << "\n=== OUTPUT SINGLY LINKED LIST (FORBIDDEN) ===\n";
    if (!head) {
        cout << "The list is empty (no forbidden files found).\n";
        return;
    }
    SNode* temp = head;
    while (temp) {
        cout << "[!] " << temp->data.name << " (" << temp->data.date << ")" << endl;
        temp = temp->next;
    }
}

SNode* filterForbidden(DNode* head, int& count) {
    SNode* sHead = nullptr;
    SNode* sTail = nullptr;
    count = 0;

    DNode* curr = head;
    while (curr) {
        if (curr->data.access == FORBIDDEN) {
            SNode* newNode = new SNode{ curr->data, nullptr };
            if (!sHead) sHead = sTail = newNode;
            else {
                sTail->next = newNode;
                sTail = newNode;
            }
            count++;
        }
        curr = curr->next;
    }
    return sHead;
}

int main() {
    DNode* list = nullptr;
    int n = getSafeInt("How many files would you like to enter? ", 1, 20);

    for (int i = 0; i < n; i++) {
        FileInfo f;
        cout << "\n--- File #" << i + 1 << " ---" << endl;
        cout << "Name: "; cin >> f.name;
        f.size = getSafeDouble("Size (KB): ");
        cout << "Date (YYYY-MM-DD): "; cin >> f.date;
        f.access = static_cast<Access>(getSafeInt("Access (0-Read, 1-Write, 2-Forbidden): ", 0, 2));

        appendDNode(list, f);
    }

    printDoubly(list);

    int forbiddenCount = 0;
    SNode* result = filterForbidden(list, forbiddenCount);

    printSingly(result);
    cout << "\nTotal forbidden files found: " << forbiddenCount << endl;

    return 0;
}