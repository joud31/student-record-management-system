#include <iostream>
using namespace std;
#include <string>

class StudentRecord {
public:
    int ID;
    string Name;
    float GPA;
    string Department;

    StudentRecord() = default;

    StudentRecord(int id, string name, float gpa, string dept) : ID(id), Name(name), GPA(gpa), Department(dept)
    {
    }
};

struct Node {
    StudentRecord data;
    Node* next;

    Node(StudentRecord s) {
        data = s;
        next = NULL;
    }
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() {
        head = NULL;
    }
    // Create a new node for the new student record
    void insert(StudentRecord s) {
        Node* temp;
        temp = new Node(s);
        // Point the new node to the current head of the list
        temp->next = head;
        // Move the head pointer to the new node (insert at beginning)
        head = temp;
        cout << "Student inserted successfully.\n";
    }

    void remove(int id) {
        Node* temp = head;
        Node* old = NULL;

        // Traverse the list to find the node with matching ID
        while (temp != NULL) {
            if (temp->data.ID == id) {
                if (temp == head) {
                    // Case 1: node to be deleted is the first node
                    head = temp->next;
                }
                else {
                    // Case 2: node is in the middle or end
                    old->next = temp->next;
                }

                // Delete the node and confirm deletion
                delete temp;
                cout << "Student deleted successfully.\n";
                return;
            }
            else {
                old = temp;
                temp = temp->next;
            }
        }
        // If ID was not found in the list
        cout << "Student with ID " << id << " not found.\n";
    }

    //Update a student's data (Name or GPA or Department)
    void updateStudent(Node* current) {
        int choice;
        cout << "what do you want to update?" << endl;
        cout << "1.Name" << endl;
        cout << "2.GPA" << endl;
        cout << "3.Department" << endl;
        cin >> choice;

        switch (choice) {
        case 1: {
            string newName;
            cout << "Enter new name: ";
            cin >> newName;
            current->data.Name = newName; //update the name
            cout << "The student's name was successfully updated\n";
            break;
        }
        case 2: {
            float newGPA;
            cout << "Enter new GPA: ";
            cin >> newGPA;
            current->data.GPA = newGPA; //update the GPA
            cout << "The student's GPA was successfully updated\n";
            break;
        }
        case 3: {
            string newDept;
            cout << "Enter new Department: ";
            cin >> newDept;
            current->data.Department = newDept; //update the department
            cout << "The student's department was successfully updated\n";
            break;
        }
        default:
            cout << "invalid choice" << endl;
        }
        return;
    }

    Node* getHead() const {
        return head;
    }

    // Converts linked list to array of StudentRecords
    StudentRecord* convertToArray(int& size) {
        size = 0;
        Node* temp = head;
        while (temp) {
            size++;
            temp = temp->next;
        }
        if (size == 0) return nullptr;

        StudentRecord* studentArray = new StudentRecord[size];
        temp = head;
        for (int i = 0; i < size; i++) {
            studentArray[i] = temp->data;
            temp = temp->next;
        }

        return studentArray;
    }
};

class Array {
public:
    // Searches for a student by ID in the array and returns a pointer to the student if found
    StudentRecord* searchStd(StudentRecord* arr, int siz, int id) {
        for (int i = 0; i < siz; i++) {
            if (arr[i].ID == id) {
                return &arr[i]; // Return address of the matched student
            }
        }
        return nullptr; // Not found
    }

    // Displays all student records in the array
    void displayStd(StudentRecord* arr, int siz) {
        for (int i = 0; i < siz; i++) {
            cout << "ID: " << arr[i].ID
                << "\n, Name: " << arr[i].Name
                << "\n, GPA: " << arr[i].GPA
                << "\n, Department: " << arr[i].Department << endl;
        }
    }
};

struct Operation {
    string action; //Action type (add,delete,update)
    StudentRecord data;
    Operation* next;
};

class Stack {
private:
    Operation* top;

public:
    Stack() {
        top = NULL;
    }

    // push a new operation onto the stack
    void push(string act, StudentRecord student) {
        Operation* newOperation;
        newOperation = new Operation;
        if (newOperation == NULL) {
            cout << "Stack is full" << endl;
            return;
        }
        newOperation->action = act;
        newOperation->data = student;
        newOperation->next = top; //make the new operation point to the current top
        top = newOperation; //update top to the new operation
    }

    // undo last operation performed on the student records 
    void pop(LinkedList& list) { // خلينا اللست كباراميتر علشان حنا داخل البوب قاعدين نستخدم فنكشنز موجوده بكلاس اللنك لست فما نقدر نستخدمه وحنا ما خليناه كباراميتر الا اذت عرفناه بالبرايفت للستاك
        if (top == NULL) {
            cout << "Empty, No operation to undo \n" << endl;
            return;
        }
        Operation* lastOperation = top;
        top = top->next;

        if (lastOperation->action == "add") {
            list.remove(lastOperation->data.ID); //undo add (remove the added student)
        }
        else if (lastOperation->action == "delete") {
            list.insert(lastOperation->data); //undo delete (reinsert the deleted student)
        }
        else if (lastOperation->action == "update") {
            Node* current = list.getHead();

            //find the student by ID and restore the old data
            while (current) {
                if (current->data.ID == lastOperation->data.ID) {
                    current->data = lastOperation->data; // undo update
                    return;
                }
                current = current->next;
            }
        }

        delete lastOperation;
        cout << "Undo successfully" << endl;
    }
};

struct RequestNode {
    string data;
    RequestNode* next;

    RequestNode(string d) {
        data = d;
        next = nullptr;
    }
};

// Linear Queue using Linked List
class RequestQueue {
private:
    RequestNode* front;
    RequestNode* rear;

public:
    RequestQueue() {
        front = nullptr;
        rear = nullptr;
    }

    // Add a new request to the queue
    void addRequest(const string& req) {
        // Create a new request node
        RequestNode* newNode = new RequestNode(req);

        // If the queue is empty, both front and rear point to new node
        if (rear == nullptr) {
            front = rear = newNode;
        }
        else {
            // Otherwise, add the new node to the end and update rear
            rear->next = newNode;
            rear = newNode;
        }

        cout << "Request added: " << req << endl;
    }

    // Process (remove) the first request in the queue
    void processRequest() {
        // Check if the queue is empty
        if (front == nullptr) {
            cout << "No requests to process.\n";
            return;
        }

        // Print and remove the front request
        cout << "Processing request: " << front->data << endl;

        RequestNode* temp = front;
        front = front->next;

        // If the queue becomes empty
        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
    }

    // Display all requests in the queue
    void displayRequests() {
        // Check if queue is empty
        if (front == nullptr) {
            cout << "No requests in the queue.\n";
            return;
        }
        // Traverse from front to rear and print each request
        cout << "Current requests:\n";
        RequestNode* temp = front;
        while (temp != nullptr) {
            cout << "- " << temp->data << endl;
            temp = temp->next;
        }
    }
};


int main() {
    LinkedList sList;
    Array sArray;
    Stack sStack;
    RequestQueue sQueue;
    int choice, id, size;
    string name, dept, request;
    float gpa;

    Node* current = NULL;
    StudentRecord* arr;

    do {
        cout << "\nStudent Record Management System\n" << endl;
        cout << "1.Add a student record" << endl;
        cout << "2.Delete a student record" << endl;
        cout << "3.Update a student record" << endl;
        cout << "4.Search for a student" << endl;
        cout << "5.Display all student records" << endl;
        cout << "6.Undo last operation" << endl;
        cout << "7.Add student request" << endl;
        cout << "8.Process student request" << endl;
        cout << "9.Display all student requests" << endl;
        cout << "-1.Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter student ID: ";
            cin >> id;
            cout << "Enter student Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter student GPA: ";
            cin >> gpa;
            cout << "Enter student Department: ";
            cin.ignore();
            getline(cin, dept);
            sList.insert(StudentRecord(id, name, gpa, dept));
            sStack.push("add", StudentRecord(id, name, gpa, dept)); //save student data for undo
            break;
        case 2:
            cout << "Enter student ID to delete";
            cin >> id;
            current = sList.getHead();
            while (current != NULL) {
                if (current->data.ID == id) {
                    sStack.push("delete", current->data); // save student data before deleting
                    break;
                }
                current = current->next;
            }
            sList.remove(id);
            break;
        case 3:
            cout << "Enter student ID to update: ";
            cin >> id;

            current = sList.getHead();
            while (current != NULL) {
                if (current->data.ID == id) {
                    sStack.push("update", current->data); // save student data before updating
                    sList.updateStudent(current);
                    break;
                }
                current = current->next;
            }
            if (current == NULL)
                cout << "Student not found\n";
            break;
        case 4: {
            cout << "Enter student ID: ";
            cin >> id;
            arr = sList.convertToArray(size);
            if (arr == nullptr || size == 0) {
                cout << "No student records available" << endl;
                break;
            }
            StudentRecord* found = sArray.searchStd(arr, size, id);
            if (found) {
                cout << "Student found:" << endl;
                cout << "ID:" << found->ID << endl;
                cout << "Name:" << found->Name << endl;
                cout << "GPA:" << found->GPA << endl;

                cout << "Department:" << found->Department << endl;
            }
            else
                cout << "Student with ID " << id << " not found" << endl;

            delete[] arr;
            break;
        }
        case 5:
            arr = sList.convertToArray(size);
            if (arr == nullptr || size == 0)
                cout << "No student records to display" << endl;
            else {
                cout << "\nStudent Records" << endl;
                sArray.displayStd(arr, size);
            }
            delete[] arr;
            break;
        case 6:
            sStack.pop(sList);
            break;
        case 7:
            cout << "Enter your request: ";
            cin.ignore();
            getline(cin, request);
            sQueue.addRequest(request);
            break;
        case 8:
            sQueue.processRequest();
            break;
        case 9:
            sQueue.displayRequests();
            break;
        case -1:
            cout << "Exit" << endl;
            break;
        default:
            cout << "invalid choice" << endl;
            break;
        }

    } while (choice != -1);

    return 0;
}


/*
temp = temp->next;
        }
    }
};


int main() {
    LinkedList sList;
    Array sArray;
    Stack sStack;
    RequestQueue sQueue;
    int choice, id, size;
    string name, dept, request;
    float gpa;

    Node* current = NULL;
    StudentRecord* arr;

    do {
        cout << "\nStudent Record Management System\n" << endl;
        cout << "1.Add a student record" << endl;
        cout << "2.Delete a student record" << endl;
        cout << "3.Update a student record" << endl;
        cout << "4.Search for a student" << endl;
        cout << "5.Display all student records" << endl;
        cout << "6.Undo last operation" << endl;
        cout << "7.Add student request" << endl;
        cout << "8.Process student request" << endl;
        cout << "9.Display all student requests" << endl;
        cout << "-1.Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter student ID: ";
            cin >> id;
            cout << "Enter student Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter student GPA: ";//////لازم احط شرط انه 0<GPA<5
            cin >> gpa;
            cout << "Enter student Department: ";
            cin.ignore();
            getline(cin, dept);
            sList.insert(StudentRecord(id, name, gpa, dept));
            sStack.push("add", StudentRecord(id, name, gpa, dept)); //save student data for undo
            break;
        case 2:
            cout << "Enter student ID to delete";
            cin >> id;
            current = sList.getHead();
            while (current != NULL) {
                if (current->data.ID == id) {
                    sStack.push("delete", current->data); // save student data before deleting
                    break;
                }
                current = current->next;
            }
            sList.remove(id);// حطيت مكانه هنا مو بعد ال sStack.push("delete", current->data) 
            // علشان يقدر يطبع ان الطالب غير موجود اذا تم ادخال اي دي مستخدم غلط
            break;
        case 3:
            cout << "Enter student ID to update: ";
            cin >> id;

            current = sList.getHead();
            while (current != NULL) {
                if (current->data.ID == id) {
                    sStack.push("update", current->data); // save student data before updating نحفظ نسخه من بيانات الطالب قبل التعديل 
                    sList.updateStudent(current); //نرسل النود نفسه مو بس البيانات علشان نعدل عليه مباشره
                    break;
                }
                current = current->next;
            }
            if (current == NULL)
                cout << "Student not found\n";
            break;
        case 4: {
            cout << "Enter student ID: ";
            cin >> id;
            arr = sList.convertToArray(size);
            if (arr == nullptr || size == 0) {
                cout << "No student records available" << endl;
                break;
            }
            StudentRecord* found = sArray.searchStd(arr, size, id);
            if (found) {
                cout << "Student found:" << endl;
                cout << "ID:" << found->ID << endl;
                cout << "Name:" << found->Name << endl;
                cout << "GPA:" << found->GPA << endl;

                cout << "Department:" << found->Department << endl;
            }
            else
                cout << "Student with ID " << id << " not found" << endl;

            delete[] arr;
            break;
        }
        case 5:
            arr = sList.convertToArray(size);
            if (arr == nullptr || size == 0)
                cout << "No student records to display" << endl;
            else {
                cout << "\nStudent Records" << endl;
                sArray.displayStd(arr, size);
            }
            delete[] arr;
            break;
        case 6:
            sStack.pop(sList);
            break;
        case 7:
            cout << "Enter your request: ";
            cin.ignore();
            getline(cin, request);
            sQueue.addRequest(request);
            break;
        case 8:
            sQueue.processRequest();
            break;
        case 9:
            sQueue.displayRequests();
            break;
        case -1:
            cout << "Exit" << endl; */