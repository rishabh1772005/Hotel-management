#ifndef ROOM_H
#define ROOM_H

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

class Room {
private:
    int roomNumber;
    string type; // "Premium" or "Deluxe"
    string acType; // "AC" or "Non-AC"
    string bedType; // "Single" or "Double"
    bool isBooked;
    string customerName;
    string customerId; // 12-digit ID
    string mobileNumber; // Mobile Number
    string bookingID; // Unique Booking ID
    string checkInTime; // Time of check-in
    int days;
    int members; // Number of guests
    
    // Dynamic Pricing Flags
    bool isWeekend;
    bool isPeakSeason;

public:
    Room();
    Room(int rNo, string t, string ac, string bed);
    
    int getRoomNumber();
    bool getIsBooked();
    string getType();
    string getAcType();
    string getBedType();
    string getCustomerName();
    string getMobileNumber();
    string getBookingID();
    
    // Updated checkIn to accept mobile number
    void checkIn(string name, string id, string mobile, int d, int m, bool weekend, bool peak);
    void checkOut();
    void displayDetail();
    string getCurrentTime(); // Helper to get formatted time
    
    double calculateRatePerDay(); 
    double calculateBill();
};

#endif
