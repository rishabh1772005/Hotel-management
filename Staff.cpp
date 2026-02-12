#include "Staff.h"

StaffManager::StaffManager() {
    nextId = 1;
    // Default staff initialized with hourly rate 0 (assuming fixed salary by default unless updated)
    // We will set a default hourly rate for demo purposes
    staffList.push_back({nextId++, "Ramesh", "Manager", 50000, 500, 0});
    staffList.push_back({nextId++, "Suresh", "Receptionist", 25000, 200, 0});
    staffList.push_back({nextId++, "Mahesh", "Cleaner", 15000, 100, 0});
}

void StaffManager::addStaff() {
    string name, role;
    double salary, rate;

    cout << "\n--- Add New Staff ---\n";
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Role: ";
    getline(cin, role);
    cout << "Enter Base Salary (Monthly): ";
    cin >> salary;
    cout << "Enter Hourly Rate (for Overtime/Hourly Calc): ";
    cin >> rate;

    staffList.push_back({nextId++, name, role, salary, rate, 0});
    cout << "Staff added successfully! Assigned ID: " << (nextId - 1) << endl;
}

void StaffManager::removeStaff() {
    int id;
    cout << "Enter Staff ID to remove: ";
    cin >> id;

    for (auto it = staffList.begin(); it != staffList.end(); ++it) {
        if (it->id == id) {
            staffList.erase(it);
            cout << "Staff removed successfully.\n";
            return;
        }
    }
    cout << "Staff ID not found.\n";
}

void StaffManager::updateStaff() {
    int id;
    cout << "Enter Staff ID to update: ";
    cin >> id;

    for (auto& staff : staffList) {
        if (staff.id == id) {
            cout << "Updating details for " << staff.name << "...\n";
            cout << "Enter New Name: ";
            cin.ignore();
            getline(cin, staff.name);
            cout << "Enter New Role: ";
            getline(cin, staff.role);
            cout << "Enter New Salary: ";
            cin >> staff.salary;
            cout << "Enter New Hourly Rate: ";
            cin >> staff.hourlyRate;
            cout << "Details updated.\n";
            return;
        }
    }
    cout << "Staff ID not found.\n";
}

void StaffManager::listStaff() {
    cout << "\n--- Staff List ---\n";
    for (const auto& staff : staffList) {
        cout << "ID: " << staff.id 
             << " | Name: " << staff.name 
             << " | Role: " << staff.role 
             << " | Base Salary: " << staff.salary 
             << " | Hourly Rate: " << staff.hourlyRate
             << " | Hours Worked: " << staff.hoursWorked << endl;
    }
}

void StaffManager::markAttendance() {
    int id, hours;
    cout << "\n--- Mark Attendance ---\n";
    cout << "Enter Staff ID: ";
    cin >> id;
    
    for(auto& staff : staffList) {
        if(staff.id == id) {
            cout << "Enter Hours Worked Today: ";
            cin >> hours;
            staff.hoursWorked += hours;
            cout << "Attendance marked. Total Hours: " << staff.hoursWorked << endl;
            return;
        }
    }
    cout << "Staff ID not found.\n";
}

void StaffManager::generateSalaryReport() {
    cout << "\n================ SALARY REPORT ================\n";
    cout << "ID | Name           | Hours | Rate  | Due Salary (Hours * Rate)\n";
    cout << "-----------------------------------------------\n";
    double totalPayout = 0;
    for(const auto& staff : staffList) {
        double due = staff.hoursWorked * staff.hourlyRate;
        totalPayout += due;
        cout << staff.id << "  | " << staff.name 
             << string(15 - staff.name.length(), ' ') << "| " 
             << staff.hoursWorked << "     | " 
             << staff.hourlyRate << "   | " 
             << due << endl;
    }
    cout << "-----------------------------------------------\n";
    cout << "TOTAL SALARY PAYOUT DUE: " << totalPayout << endl;
    cout << "===============================================\n";
}
