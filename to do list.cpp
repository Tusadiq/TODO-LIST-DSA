#include <iostream>
using namespace std;

struct notepad {
    string data;
    notepad *link;
};

class list {
private:
    notepad *start;

public:
    list() {
        start = NULL;
    }

    // Create / Add
    void append(string x) {
        if (start == NULL) {
            start = new notepad;
            start->data = x;
            start->link = NULL;
        } else {
            notepad *cur = start;
            while (cur->link != NULL) {
                cur = cur->link;
            }
            notepad *temp = new notepad;
            temp->data = x;
            temp->link = NULL;
            cur->link = temp;
        }
    }

    // Update
    void update() {
        if (start == NULL) {
            cout << "Linked list is empty\n";
            return;
        }

        int pos = 1, userpos;
        string val;

        display(); // show current list
        cout << "Which position do you want to update? ";
        cin >> userpos;
        cin.ignore();
        cout << "Enter new data: ";
        getline(cin, val);

        notepad *cur = start;
        while (cur != NULL) {
            if (pos == userpos) {
                cur->data = val;
                cout << "Value updated successfully!\n";
                return;
            }
            cur = cur->link;
            pos++;
        }

        cout << "Position not found!\n";
    }

    // Delete
    void remove() {
        if (start == NULL) {
            cout << "Linked list is empty\n";
            return;
        }

        int pos = 1, userpos;
        display();
        cout << "Which position do you want to delete? ";
        cin >> userpos;

        notepad *cur = start;
        notepad *prev = NULL;

        if (userpos == 1) { // delete first node
            start = start->link;
            delete cur;
            cout << "Node deleted successfully!\n";
            return;
        }

        while (cur != NULL) {
            if (pos == userpos) {
                prev->link = cur->link;
                delete cur;
                cout << "Node deleted successfully!\n";
                return;
            }
            prev = cur;
            cur = cur->link;
            pos++;
        }

        cout << "Position not found!\n";
    }

    // Display
    void display() {
        if (start == NULL) {
            cout << "List is empty\n";
            return;
        }
        notepad *cur = start;
        int pos = 1;
        cout << "\nCurrent To-Do List:\n";
        while (cur != NULL) {
            cout << pos << ": " << cur->data << endl;
            cur = cur->link;
            pos++;
        }
        cout << endl;
    }
};

int main() {
    list l;
    int choice;
    string item;

menu: // goto label
    cout << "====== TO-DO LIST MENU ======\n";
    cout << "1. Add item\n";
    cout << "2. Display list\n";
    cout << "3. Update item\n";
    cout << "4. Delete item\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore();

    switch (choice) {
        case 1:
            cout << "Enter item to add: ";
            getline(cin, item);
            l.append(item);
            cout << "Item added successfully!\n\n";
            goto menu;
        case 2:
            l.display();
            goto menu;
        case 3:
            l.update();
            goto menu;
        case 4:
            l.remove();
            goto menu;
        case 5:
            cout << "Exiting program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n\n";
            goto menu;
    }

    return 0;
}

