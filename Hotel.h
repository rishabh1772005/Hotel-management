#ifndef HOTEL_H
#define HOTEL_H

#include "Room.h"
#include "Restaurant.h"
#include "Staff.h"
#include "Bill.h" 
#include <vector>

class Hotel {
private:
    vector<Room> rooms;
    Restaurant restaurant;
    StaffManager staffManager;
    double totalRevenue;
    
    bool isValidID(string id); 

public:
    Hotel();
    void bookRoom();
    void orderFood();
    void checkOut();
    void showRoomStatus();
    
    // New Operations
    void searchBooking();
    void showDashboard();
    
    // Services & Feedback
    void manageServices();
    void showGallery();
    void collectFeedback();

    // Admin & Staff
    void adminPanel();
    void generateReports();
};

#endif
