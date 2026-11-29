# Hospital Queue Management System

**Course:** CS214 – Data Structures  
**Institution:** College of Computer, Qassim University  

---

## Group Members & Contributions

| # | Student Name | University ID | Section | Project Role & Contribution |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Ahmed Almutairi | `441108636` | `XXXX` | Doubly Linked List (`PatientList` core structure, Add & Print) |
| 2 | Saud Albeshri  | `441108626` | `XXXX` | Search, Edit, and Delete operations in `PatientList` |
| 3 | Saleh Almubarak | `442106343` | `XXXX` | Regular Clinic Queue (`RegularQueue` – FIFO implementation) |
| 4 | Mohammad  Almani | `431109297` | `XXXX` | Emergency Priority Queue (`EmergencyPriorityQueue` – Max-Heap) |
| 5 | Faris Alotaibi | `451110193` | `XXXX` | File Handling (`patients.txt` I/O), Input Validation & Main Menu |

---

## Project Overview

A menu-driven C++ application designed to organize hospital patient flow by separating routine clinic visits from urgent emergency cases. Patients are classified according to a medical severity scale (`1` to `5`) and routed automatically into the appropriate queue while maintaining persistent storage in `patients.txt`.

### Key Features
- **Add New Patient:** Registers patient details and routes them to either the Regular Queue (`1–3`) or Emergency Priority Queue (`4–5`).
- **Search Patient:** Retrieves complete patient records and status (`Waiting` / `Served`) by ID.
- **Edit Patient Details:** Updates patient information and dynamically rebuilds waiting queues if severity changes.
- **Delete Patient Record:** Removes records from the master list, active queues, and storage file.
- **Print All Records:** Displays all registered patients stored in the system.
- **Display & Serve Queues:** Calls the highest-severity emergency patient first or serves regular clinic patients in arrival order.
- **Persistent File Storage:** Automatically loads existing records from `patients.txt` at startup and saves updates after every operation.

---

## Data Structures Used

1. **Doubly Linked List (`PatientList`) – *In-Course Data Structure***
   - **Purpose:** Acts as the master database storing all registered patients.
   - **Why:** Allows dynamic memory allocation without fixed size limits and supports efficient `O(1)` node deletion once located.

2. **Linear Queue / FIFO (`RegularQueue`) – *In-Course Data Structure***
   - **Purpose:** Manages routine clinic patients with severity levels `1` to `3`.
   - **Why:** Ensures fair First-In, First-Out (FIFO) ordering with `O(1)` `enqueue` and `dequeue` operations.

3. **Priority Queue / Max-Heap (`EmergencyPriorityQueue`) – *Out-of-Course Data Structure***
   - **Purpose:** Manages critical emergency cases with severity levels `4` and `5`.
   - **Why:** Guarantees immediate `O(1)` access to the highest-severity patient and maintains heap order in `O(log n)` time (with FIFO tie-breaking for equal severity).

---

## How to Compile & Run

1. Open the project folder in your C++ IDE (Dev-C++, VS Code, or Code::Blocks) or terminal.
2. Compile the source code:
   ```bash
   g++ CS214.cpp -o hospital_queue
