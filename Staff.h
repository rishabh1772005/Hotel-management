#ifndef STAFF_H
#define STAFF_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Staff {
    int id;
    string name;
    string role;
    double salary; // Base Salary (or Monthly Fixed)
    double hourlyRate; // For hourly calculations
    int hoursWorked;   // Total hours worked
};

class StaffManager {
private:
    vector<Staff> staffList;
    int nextId;

public:
    StaffManager();
    void addStaff();
    void removeStaff();
    void updateStaff();
    void listStaff();
    
    // New Methods
    void markAttendance();
    void generateSalaryReport();
};

#endif
