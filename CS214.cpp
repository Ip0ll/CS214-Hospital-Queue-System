#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <utility>
#include <cstdlib>

using namespace std;


struct Patient {
    int id;
    string name;
    int age;
    string condition;
    int severity;   
    bool served;    
};


struct DLLNode {
    Patient data;
    DLLNode* prev;
    DLLNode* next;
};

class PatientList {
private:
    DLLNode* head;
    DLLNode* tail;

public:
    PatientList() : head(nullptr), tail(nullptr) {}

    ~PatientList() {
        while (head) { DLLNode* temp = head; head = head->next; delete temp; }
    }

    bool exists(int id) {
        DLLNode* curr = head;
        while (curr != nullptr) {
            if (curr->data.id == id) return true;
            curr = curr->next;
        }
        return false;
    }

    void addPatient(Patient p) {
        DLLNode* newNode = new DLLNode{p, nullptr, nullptr};
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    DLLNode* searchById(int id) {
        DLLNode* curr = head;
        while (curr != nullptr) {
            if (curr->data.id == id) return curr;
            curr = curr->next;
        }
        return nullptr;
    }

    bool deleteById(int id) {
        DLLNode* target = searchById(id);
        if (target == nullptr) return false;

        if (target == head && target == tail) {
            head = tail = nullptr;
        } else if (target == head) {
            head = head->next;
            head->prev = nullptr;
        } else if (target == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        } else {
            target->prev->next = target->next;
            target->next->prev = target->prev;
        }
        delete target;
        return true;
    }

    void markAsServed(int id) {
        DLLNode* target = searchById(id);
        if (target != nullptr) {
            target->data.served = true;
        }
    }

    void printAll() {
        if (head == nullptr) {
            cout << "\n[!] No patient records found.\n";
            return;
        }
        cout << "\n================ ALL REGISTERED PATIENTS ================\n";
        DLLNode* curr = head;
        while (curr != nullptr) {
            cout << "ID: " << curr->data.id
                 << " | Name: " << curr->data.name
                 << " | Age: " << curr->data.age
                 << " | Condition: " << curr->data.condition
                 << " | Severity: " << curr->data.severity << "/5"
                 << " | Status: " << (curr->data.served ? "Served" : "Waiting") << "\n";
            curr = curr->next;
        }
        cout << "=========================================================\n";
    }

    void saveToFile(const string& filename) {
        ofstream outFile(filename);
        if (!outFile) { cerr << "Unable to save file.\n"; return; }

        DLLNode* curr = head;
        while (curr != nullptr) {
            outFile << curr->data.id << "|"
                    << curr->data.name << "|"
                    << curr->data.age << "|"
                    << curr->data.condition << "|"
                    << curr->data.severity << "|"
                    << (curr->data.served ? 1 : 0) << "\n";
            curr = curr->next;
        }
        outFile.close();
    }

    DLLNode* getHead() { return head; }
};


struct QNode {
    int patientId;
    string patientName;
    QNode* next;
};

class RegularQueue {
private:
    QNode* front;
    QNode* rear;

public:
    RegularQueue() : front(nullptr), rear(nullptr) {}

    ~RegularQueue() {
        while (front) { QNode* temp = front; front = front->next; delete temp; }
    }

    void updateName(int id, const string& name) {
        for (QNode* p = front; p; p = p->next)
            if (p->patientId == id) p->patientName = name;
    }

    bool isEmpty() { return front == nullptr; }

    void enqueue(int id, string name) {
        QNode* newNode = new QNode{id, name, nullptr};
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    bool dequeue(int& outId, string& outName) {
        if (isEmpty()) return false;
        QNode* temp = front;
        outId = temp->patientId;
        outName = temp->patientName;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        return true;
    }

    void removeById(int id) {
        QNode* curr = front;
        QNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->patientId == id) {
                if (prev == nullptr) front = curr->next;
                else prev->next = curr->next;
                if (curr == rear) rear = prev;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    void display() {
        cout << "\n--- Regular Clinic Queue (FIFO) ---\n";
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        QNode* curr = front;
        int pos = 1;
        while (curr != nullptr) {
            cout << pos++ << ". [ID: " << curr->patientId << "] " << curr->patientName << "\n";
            curr = curr->next;
        }
    }
};


struct HeapItem {
    int patientId;
    string patientName;
    int severity;
    unsigned long long order;
};

class EmergencyPriorityQueue {
private:
    vector<HeapItem> heap;
    unsigned long long nextOrder = 0;
    int size;

    bool higher(const HeapItem& a, const HeapItem& b) {
        return a.severity > b.severity || (a.severity == b.severity && a.order < b.order);
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (higher(heap[index], heap[parent])) {
                swap(heap[index], heap[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < size && higher(heap[left], heap[largest]))
                largest = left;
            if (right < size && higher(heap[right], heap[largest]))
                largest = right;

            if (largest != index) {
                swap(heap[index], heap[largest]);
                index = largest;
            } else {
                break;
            }
        }
    }

public:
    EmergencyPriorityQueue() : size(0) {}

    bool isEmpty() { return size == 0; }

    void insert(int id, string name, int severity) {
        heap.push_back({id, name, severity, nextOrder++});
        heapifyUp(size);
        size++;
    }

    void updateName(int id, const string& name) {
        for (auto& item : heap) if (item.patientId == id) item.patientName = name;
    }

    bool extractMax(HeapItem& topItem) {
        if (isEmpty()) return false;
        topItem = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heap.pop_back();
        heapifyDown(0);
        return true;
    }

    void removeById(int id) {
        for (int i = 0; i < size; i++) {
            if (heap[i].patientId == id) {
                heap[i] = heap[size - 1];
                size--;
                heap.pop_back();
                if (i < size) {
                    if (i > 0 && higher(heap[i], heap[(i-1)/2])) heapifyUp(i);
                    else heapifyDown(i);
                }
                return;
            }
        }
    }

    void display() {
        cout << "\n--- Emergency Priority Queue (Max-Heap) ---\n";
        if (isEmpty()) {
            cout << "No critical emergency cases waiting.\n";
            return;
        }
        for (int i = 0; i < size; i++) {
            cout << "- [ID: " << heap[i].patientId << "] " << heap[i].patientName
                 << " (Severity: " << heap[i].severity << "/5)\n";
        }
    }
};


void loadData(const string& filename, PatientList& list, RegularQueue& regQ, EmergencyPriorityQueue& erQ) {
    ifstream inFile(filename);
    if (!inFile) return;

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, name, ageStr, condition, sevStr, servedStr;

        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, ageStr, '|');
        getline(ss, condition, '|');
        getline(ss, sevStr, '|');
        getline(ss, servedStr, '|');

        try {
        Patient p;
        p.id = stoi(idStr);
        p.name = name;
        p.age = stoi(ageStr);
        p.condition = condition;
        p.severity = stoi(sevStr);
        p.served = (stoi(servedStr) == 1);

        if (p.id <= 0 || p.age < 0 || p.age > 130 || p.severity < 1 || p.severity > 5 || list.exists(p.id)) continue;
        list.addPatient(p);
        if (!p.served) {
            if (p.severity >= 4) erQ.insert(p.id, p.name, p.severity);
            else regQ.enqueue(p.id, p.name);
        }
        } catch (const exception&) { cerr << "Skipping invalid record.\n"; }
    }
    inFile.close();
}

int readInt(int low, int high) {
    string line;
    while (getline(cin >> ws, line)) {
        stringstream ss(line);
        int value; char extra;
        if (ss >> value && !(ss >> extra) && value >= low && value <= high) return value;
        cout << "Invalid number. Try again: ";
    }
    exit(0);
}

string readText() {
    string value;
    while (getline(cin, value)) {
        if (!value.empty() && value.find('|') == string::npos) return value;
        cout << "Enter nonempty text without |: ";
    }
    exit(0);
}

int main() {
    const string FILENAME = "patients.txt";
    PatientList masterList;
    RegularQueue regularQueue;
    EmergencyPriorityQueue emergencyQueue;

    loadData(FILENAME, masterList, regularQueue, emergencyQueue);

    int choice;
    do {
        cout << "\n=============================================\n";
        cout << "       HOSPITAL QUEUE MANAGEMENT SYSTEM      \n";
        cout << "=============================================\n";
        cout << "1. Add New Patient\n";
        cout << "2. Search Patient (by ID)\n";
        cout << "3. Edit Patient Details\n";
        cout << "4. Delete Patient Record\n";
        cout << "5. Print All Registered Patients\n";
        cout << "6. Display Waiting Queues (Regular & ER)\n";
        cout << "7. Call Next Patient (Serve)\n";
        cout << "0. Save & Exit\n";
        cout << "---------------------------------------------\n";
        cout << "Enter your choice: ";
        choice = readInt(0, 7);

        if (choice == 1) {
            Patient p;
            cout << "Enter Patient ID: ";
            p.id = readInt(1, 2147483647);
            if (masterList.exists(p.id)) {
                cout << "[!] Error: Patient ID already exists.\n";
                continue;
            }

            cout << "Enter Full Name: ";
            p.name = readText();
            cout << "Enter Age: ";
            p.age = readInt(0, 130);

            cout << "Enter Medical Condition: ";
            p.condition = readText();
            cout << "Enter Severity (1=Low to 5=Critical): ";
            p.severity = readInt(1, 5);
            if (p.severity < 1) p.severity = 1;
            if (p.severity > 5) p.severity = 5;
            p.served = false;

            masterList.addPatient(p);
            if (p.severity >= 4) {
                emergencyQueue.insert(p.id, p.name, p.severity);
                cout << "[+] Added to Master Records & EMERGENCY Priority Queue.\n";
            } else {
                regularQueue.enqueue(p.id, p.name);
                cout << "[+] Added to Master Records & REGULAR Clinic Queue.\n";
            }
            masterList.saveToFile(FILENAME);

        } else if (choice == 2) {
            int id;
            cout << "Enter Patient ID to search: ";
            id = readInt(1, 2147483647);
            DLLNode* res = masterList.searchById(id);
            if (res == nullptr) {
                cout << "[!] Patient not found.\n";
            } else {
                cout << "\n--- Patient Found ---\n";
                cout << "ID        : " << res->data.id << "\n";
                cout << "Name      : " << res->data.name << "\n";
                cout << "Age       : " << res->data.age << "\n";
                cout << "Condition : " << res->data.condition << "\n";
                cout << "Severity  : " << res->data.severity << "/5\n";
                cout << "Status    : " << (res->data.served ? "Served" : "Waiting") << "\n";
            }

        } else if (choice == 3) {
            int id;
            cout << "Enter Patient ID to edit: ";
            id = readInt(1, 2147483647);
            DLLNode* res = masterList.searchById(id);
            if (res == nullptr) {
                cout << "[!] Patient not found.\n";
            } else {
    
                cout << "Enter New Name (current: " << res->data.name << "): ";
                res->data.name = readText();
                cout << "Enter New Age (current: " << res->data.age << "): ";
                res->data.age = readInt(0, 130);
    
                cout << "Enter New Condition (current: " << res->data.condition << "): ";
                res->data.condition = readText();
                int oldSeverity = res->data.severity;
                cout << "Enter New Severity (1-5): ";
                res->data.severity = readInt(1, 5);
                if (!res->data.served) {
                    if (oldSeverity != res->data.severity) {
                       
                        for (DLLNode* n = masterList.getHead(); n; n = n->next) {
                            regularQueue.removeById(n->data.id);
                            emergencyQueue.removeById(n->data.id);
                        }
                        for (DLLNode* n = masterList.getHead(); n; n = n->next) {
                            Patient& patient = n->data;
                            if (!patient.served) {
                                if (patient.severity >= 4) emergencyQueue.insert(patient.id, patient.name, patient.severity);
                                else regularQueue.enqueue(patient.id, patient.name);
                            }
                        }
                    } else {
                        regularQueue.updateName(id, res->data.name);
                        emergencyQueue.updateName(id, res->data.name);
                    }
                }
                masterList.saveToFile(FILENAME);
                cout << "[+] Patient record updated successfully.\n";
            }

        } else if (choice == 4) {
            int id;
            cout << "Enter Patient ID to delete: ";
            id = readInt(1, 2147483647);
            if (masterList.deleteById(id)) {
                regularQueue.removeById(id);
                emergencyQueue.removeById(id);
                masterList.saveToFile(FILENAME);
                cout << "[+] Patient deleted from system and queues.\n";
            } else {
                cout << "[!] Patient ID not found.\n";
            }

        } else if (choice == 5) {
            masterList.printAll();

        } else if (choice == 6) {
            emergencyQueue.display();
            regularQueue.display();

        } else if (choice == 7) {
            int qChoice;
            cout << "1. Serve Next Emergency Patient (Priority Queue)\n";
            cout << "2. Serve Next Regular Clinic Patient (FIFO Queue)\n";
            cout << "Choose queue: ";
            qChoice = readInt(1, 2);

            if (qChoice == 1) {
                HeapItem nextER;
                if (emergencyQueue.extractMax(nextER)) {
                    masterList.markAsServed(nextER.patientId);
                    
                    masterList.saveToFile(FILENAME);
                    cout << "[>>>] Calling EMERGENCY Patient: " << nextER.patientName
                         << " (ID: " << nextER.patientId << ", Severity: " << nextER.severity << "/5)\n";
                } else {
                    cout << "[!] Emergency queue is empty.\n";
                }
            } else if (qChoice == 2) {
                int pId;
                string pName;
                if (regularQueue.dequeue(pId, pName)) {
                    masterList.markAsServed(pId);
                    masterList.saveToFile(FILENAME);
                    cout << "[>>>] Calling REGULAR Patient: " << pName << " (ID: " << pId << ")\n";
                } else {
                    cout << "[!] Regular queue is empty.\n";
                }
            }

        } else if (choice == 0) {
            masterList.saveToFile(FILENAME);
            cout << "Data saved to " << FILENAME << ". Exiting...\n";
        } else {
            cout << "[!] Invalid option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
