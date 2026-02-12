#include "Room.h"
#include <cstdlib>
#include <ctime>

Room::Room() {
    roomNumber = 0;
    type = "";
    acType = "";
    bedType = "";
    isBooked = false;
    customerName = "";
    customerId = "";
    mobileNumber = "";
    bookingID = "";
    checkInTime = "";
    days = 0;
    members = 0;
    isWeekend = false;
    isPeakSeason = false;
}

Room::Room(int rNo, string t, string ac, string bed) {
    roomNumber = rNo;
    type = t;
    acType = ac;
    bedType = bed;
    isBooked = false;
    customerName = "";
    customerId = "";
    mobileNumber = "";
    bookingID = "";
    checkInTime = "";
    days = 0;
    members = 0;
    isWeekend = false;
    isPeakSeason = false;
}

int Room::getRoomNumber() { return roomNumber; }
bool Room::getIsBooked() { return isBooked; }
string Room::getType() { return type; }
string Room::getAcType() { return acType; }
string Room::getBedType() { return bedType; }
string Room::getCustomerName() { return customerName; }
string Room::getMobileNumber() { return mobileNumber; }
string Room::getBookingID() { return bookingID; }

string Room::getCurrentTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string timeStr(dt);
    // Remove newline at end
    if (!timeStr.empty() && timeStr[timeStr.length()-1] == '\n') {
        timeStr.erase(timeStr.length()-1);
    }
    return timeStr;
}

void Room::checkIn(string name, string id, string mobile, int d, int m, bool weekend, bool peak) {
    customerName = name;
    customerId = id;
    mobileNumber = mobile;
    days = d;
    members = m;
    isWeekend = weekend;
    isPeakSeason = peak;
    isBooked = true;
    checkInTime = getCurrentTime();
    
    // Generate Booking ID: HH + Year + Random 4 digits
    srand(time(0) + roomNumber); // Seed
    bookingID = "HH2025" + to_string(rand() % 9000 + 1000);
    
    cout << "Room " << roomNumber << " booked successfully!\n";
    cout << "Booking ID: " << bookingID << endl;
    cout << "Check-in Time: " << checkInTime << endl;
}

void Room::checkOut() {
    isBooked = false;
    customerName = "";
    customerId = "";
    mobileNumber = "";
    bookingID = "";
    checkInTime = "";
    days = 0;
    members = 0;
    isWeekend = false;
    isPeakSeason = false;
    cout << "Room " << roomNumber << " vacated." << endl;
}

void Room::displayDetail() {
    cout << "Room Number: " << roomNumber << endl;
    cout << "Type: " << type << endl;
    cout << "AC/Non-AC: " << acType << endl;
    cout << "Bed Type: " << bedType << endl;
    if (isBooked) {
        cout << "Status: Occupied\n";
        cout << "Guest: " << customerName << " (ID: " << customerId << ")\n";
        cout << "Mobile: " << mobileNumber << endl;
        cout << "Booking ID: " << bookingID << endl;
        cout << "Check-in: " << checkInTime << endl;
        cout << "Guests: " << members << endl;
        if(isWeekend) cout << "Processing: Weekend Rates (+20%)\n";
        if(isPeakSeason) cout << "Processing: Peak Season Rates (+35%)\n";
    } else {
        cout << "Status: Available" << endl;
    }
    cout << "-----------------------" << endl;
}

double Room::calculateRatePerDay() {
    double rate = 0;
    if (type == "Premium") {
        rate += 2000;
    } else { // Deluxe
        rate += 1500;
    }
    
    if (acType == "AC") {
        rate += 1000;
    }

    if (bedType == "Double") {
        rate += 500;
    }

    if (isWeekend) {
        rate += (rate * 0.20);
    }
    
    if (isPeakSeason) {
        rate += (rate * 0.35);
    }
    
    return rate;
}

double Room::calculateBill() {
    return calculateRatePerDay() * days;
}
