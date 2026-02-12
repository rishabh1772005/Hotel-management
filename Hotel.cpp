#include "Hotel.h"
#include <fstream>
#include <cstdlib>
#include <iomanip>

Hotel::Hotel() {
    totalRevenue = 0.0;
    // Rooms 101-105: Premium, AC, Double Bed
    for (int i = 0; i < 5; ++i) {
        rooms.push_back(Room(101 + i, "Premium", "AC", "Double"));
    }
    // Rooms 106-110: Deluxe, Non-AC, Single Bed
    for (int i = 0; i < 5; ++i) {
        rooms.push_back(Room(106 + i, "Deluxe", "Non-AC", "Single"));
    }
}

bool Hotel::isValidID(string id) {
    if (id.length() != 12) return false;
    for (char c : id) {
        if (!isdigit(c)) return false;
    }
    return true;
}

void Hotel::bookRoom() {
    int rNo;
    int days;
    int members;
    string name, id, mobile;
    bool isWeekend = false;
    bool isPeak = false;
    char choice;
    
    cout << "\n--- Available Rooms ---\n";
    for (auto& room : rooms) {
        if (!room.getIsBooked()) {
            cout << room.getRoomNumber() << " (" << room.getType() << ", " 
                 << room.getAcType() << ", " << room.getBedType() << ") - Base Price: " 
                 << room.calculateRatePerDay() << "/day\n";
        }
    }
    
    cout << "\nEnter Room Number to book (or 0 to Go Back): ";
    cin >> rNo;
    
    if (rNo == 0) return;

    bool found = false;
    for (auto& room : rooms) {
        if (room.getRoomNumber() == rNo) {
            found = true;
            if (room.getIsBooked()) {
                cout << "Room is already booked!\n";
            } else {
                // Dynamic Pricing Inputs
                cout << "Is this a Weekend booking? (y/n): ";
                cin >> choice; 
                if(choice == 'y' || choice == 'Y') isWeekend = true;

                cout << "Is this Peak Season? (y/n): ";
                cin >> choice;
                if(choice == 'y' || choice == 'Y') isPeak = true;

                double tempRate = room.calculateRatePerDay(); 
                if(isWeekend) tempRate += (tempRate * 0.20);
                if(isPeak) tempRate += (tempRate * 0.35);

                cout << "Applied Rate (Dynamic): " << tempRate << " per day.\n";

                // ID Validation
                while (true) {
                    cout << "Enter 12-digit ID Number (or 0 to Go Back): ";
                    cin >> id;
                    if (id == "0") return;
                    if (isValidID(id)) break;
                    cout << "Invalid ID! Must be exactly 12 digits.\n";
                }

                cout << "Enter Customer Name: ";
                cin.ignore();
                getline(cin, name);
                
                cout << "Enter Mobile Number: ";
                getline(cin, mobile);
                
                cout << "Enter Number of Members: ";
                cin >> members;

                cout << "Enter Number of Days: ";
                cin >> days;
                room.checkIn(name, id, mobile, days, members, isWeekend, isPeak);
            }
            break;
        }
    }
    if (!found) cout << "Invalid Room Number!\n";
}

void Hotel::searchBooking() {
    int choice;
    cout << "\n--- Search Booking ---\n";
    cout << "1. Search by Name\n";
    cout << "2. Search by Room Number\n";
    cout << "3. Search by Mobile Number\n";
    cout << "4. Go Back\n";
    cout << "Enter Choice: ";
    cin >> choice;
    
    if (choice == 4) return;
    
    bool found = false;
    if (choice == 1) {
        string searchName;
        cout << "Enter Customer Name: ";
        cin.ignore();
        getline(cin, searchName);
        for(auto& r : rooms) {
            if(r.getIsBooked() && r.getCustomerName() == searchName) {
                r.displayDetail();
                found = true;
            }
        }
    } else if (choice == 2) {
        int rNum;
        cout << "Enter Room Number: ";
        cin >> rNum;
        for(auto& r : rooms) {
            if(r.getRoomNumber() == rNum) {
                r.displayDetail();
                found = true;
            }
        }
    } else if (choice == 3) {
        string searchMobile;
        cout << "Enter Mobile Number: ";
        cin.ignore();
        getline(cin, searchMobile);
        for(auto& r : rooms) {
            if(r.getIsBooked() && r.getMobileNumber() == searchMobile) {
                r.displayDetail();
                found = true;
            }
        }
    } else {
        cout << "Invalid Choice.\n";
        return;
    }
    
    if(!found) cout << "No booking found with the given details.\n";
}

void Hotel::showDashboard() {
    cout << "\n================================ HOTEL DASHBOARD ================================\n";
    cout << left << setw(10) << "Room No" 
         << setw(15) << "Status" 
         << setw(20) << "Guest Name" 
         << setw(15) << "Booking ID"
         << setw(25) << "Check-in Time" << endl;
    cout << "---------------------------------------------------------------------------------\n";
    
    for(auto& r : rooms) {
        cout << left << setw(10) << r.getRoomNumber();
        if(r.getIsBooked()) {
             cout << setw(15) << "Occupied" 
                  << setw(20) << r.getCustomerName().substr(0,19) 
                  << setw(15) << r.getBookingID()
                  << setw(25) << r.getCurrentTime();
        } else {
             cout << setw(15) << "Available" 
                  << setw(20) << "-" 
                  << setw(15) << "-"
                  << setw(25) << "-";
        }
        cout << endl;
    }
    cout << "=================================================================================\n";
}

void Hotel::orderFood() {
    int rNo;
    cout << "\nEnter Room Number for Food Order (or 0 to Go Back): ";
    cin >> rNo;
    
    if (rNo == 0) return;

    bool found = false;
    for (auto& room : rooms) {
        if (room.getRoomNumber() == rNo) {
            found = true;
            if (room.getIsBooked()) {
                restaurant.takeOrder(rNo);
            } else {
                cout << "Room " << rNo << " is not currently occupied. Cannot order food.\n";
            }
            break;
        }
    }
    if (!found) cout << "Invalid Room Number!\n";
}

void Hotel::checkOut() {
    int rNo;
    string coupon;
    cout << "\nEnter Room Number for Checkout (or 0 to Go Back): ";
    cin >> rNo;
    
    if (rNo == 0) return;

    bool found = false;
    for (auto& room : rooms) {
        if (room.getRoomNumber() == rNo) {
            found = true;
            if (!room.getIsBooked()) {
                cout << "Room " << rNo << " is empty!\n";
            } else {
                double roomBill = room.calculateBill();
                double foodBill = restaurant.getBill(rNo);
                double subTotal = roomBill + foodBill;
                
                cout << "\n======= PRE-INVOICE =======\n";
                cout << "Room Rent: " << roomBill << endl;
                cout << "Food Bill: " << foodBill << endl;
                cout << "Subtotal: " << subTotal << endl;
                
                double discount = 0;
                
                // Loyalty Check
                cout << "Do you have a Membership? (Gold/Silver/Platinum/None): ";
                string memType;
                cin >> memType;
                double loyaltyDisc = Bill::checkLoyaltyDiscount(subTotal, memType);
                if(loyaltyDisc > 0) {
                    cout << "Loyalty Discount Applied: " << loyaltyDisc << endl;
                    discount += loyaltyDisc;
                }

                // Coupon Check (Stackable if desired, logic allows additive discount)
                cout << "Enter Coupon Code (or 'none'): ";
                cin >> coupon;
                double couponDisc = Bill::applyDiscount(subTotal, coupon);
                if (couponDisc > 0) {
                    cout << "Coupon Applied! Discount: " << couponDisc << endl;
                    discount += couponDisc;
                }
                
                double afterDiscount = subTotal - discount;
                double tax = Bill::calculateGST(afterDiscount);
                double finalTotal = afterDiscount + tax;
                
                cout << "Total Discount: " << discount << endl;
                cout << "Tax (GST): " << tax << endl;
                cout << "GRAND TOTAL: " << finalTotal << endl;
                cout << "===========================\n";

                cout << "\n--- Select Payment Method ---\n";
                cout << "1. Cash\n2. Card\n3. UPI\n4. Online Banking\n5. Wallet\n";
                int pMethod;
                cout << "Enter Choice: ";
                cin >> pMethod;
                
                string methodStr = "Cash";
                if(pMethod==2) methodStr="Card";
                else if(pMethod==3) methodStr="UPI";
                else if(pMethod==4) methodStr="Online Banking";
                else if(pMethod==5) methodStr="Wallet";
                
                cout << "Payment of " << finalTotal << " received via " << methodStr << ".\n";
                totalRevenue += finalTotal;
                
                Bill::generateInvoice(room, roomBill, foodBill, discount, tax, finalTotal, methodStr);

                room.checkOut();
            }
            break;
        }
    }
    if (!found) cout << "Invalid Room Number!\n";
}

void Hotel::showRoomStatus() {
    showDashboard(); 
}

void Hotel::manageServices() {
    int rNo, serviceChoice;
    cout << "\nEnter Room Number for Service (or 0 to Go Back): ";
    cin >> rNo;
    
    if (rNo == 0) return;

    bool found = false;
    for (auto& room : rooms) {
        if (room.getRoomNumber() == rNo) {
            found = true;
            if (!room.getIsBooked()) {
                cout << "Room " << rNo << " is not occupied.\n";
            } else {
                cout << "\n--- Select Service ---\n";
                cout << "1. Cleaning Room\n";
                cout << "2. Change Bedsheet\n";
                cout << "3. Clean Washroom\n";
                cout << "Enter Choice (0 to Go Back): ";
                cin >> serviceChoice;
                
                switch(serviceChoice) {
                    case 0: return;
                    case 1: cout << "Request Sent: Room cleaning triggered for " << rNo << ".\n"; break;
                    case 2: cout << "Request Sent: Bedsheet change triggered for " << rNo << ".\n"; break;
                    case 3: cout << "Request Sent: Washroom cleaning triggered for " << rNo << ".\n"; break;
                    default: cout << "Invalid service choice.\n";
                }
            }
            break;
        }
    }
    if (!found) cout << "Invalid Room Number!\n";
}

void Hotel::showGallery() {
    cout << "\n--- Premium Room Gallery ---\n";
    cout << R"(
      ______________________
     |  __________________  |
     | |   Double Bed     | |
     | |   [========]     | |
     | |   [        ]     | |
     | |__________________| |
     |    __  __  __   __   |
     |   |  ||  ||  | |  |  |
     |___|__||__||__| |__|__|
    )";
    cout << "\n[PREMIUM ROOM FEATURES]\n";
    cout << "* King Size Double Bed\n";
    cout << "* Air Conditioned (AC)\n";
    cout << "* 55\" Smart TV\n";
    cout << "* Free Wi-Fi\n";
    cout << "* Mini Bar\n";

    cout << "\n\n--- Deluxe Room Gallery ---\n";
    cout << R"(
      ______________________
     |  __________________  |
     | |   Single Bed     | |
     | |   [========]     | |
     | |                  | |
     | |__________________| |
     |    __   __   __      |
     |   |  | |  | |  |     |
     |___|__| |__| |__|_____|
    )";
    cout << "\n[DELUXE ROOM FEATURES]\n";
    cout << "* Single Comfort Bed\n";
    cout << "* No AC (Fan Only)\n";
    cout << "* 32\" LED TV\n";
    cout << "* Free Breakfast\n";
    
    cout << "\nPress any key to return...\n";
    system("pause > nul");
}

void Hotel::collectFeedback() {
    int stars;
    string comment;
    
    cout << "\n--- Customer Feedback ---\n";
    while(true) {
        cout << "Rate us (1-5 Stars): ";
        cin >> stars;
        if(stars >= 1 && stars <= 5) break;
        cout << "Please enter a value between 1 and 5.\n";
    }
    
    cout << "Any Comments: ";
    cin.ignore();
    getline(cin, comment);
    
    ofstream file("reviews.txt", ios::app);
    if(file.is_open()) {
        string starStr = "";
        for(int i=0; i<stars; ++i) starStr += "*";
        file << "Rating: " << starStr << " (" << stars << "/5) | Comment: " << comment << endl;
        file.close();
        cout << "Thank you for your feedback!\n";
    } else {
        cout << "Error saving feedback.\n";
    }
}

void Hotel::adminPanel() {
    string password;
    cout << "\n--- ADMIN LOGIN ---\n";
    cout << "Enter Password: ";
    cin >> password;
    
    if(password != "admin123") {
        cout << "Access Denied!\n";
        return;
    }
    
    int choice;
    while(true) {
        cout << "\n=== ADMIN PANEL ===\n";
        cout << "1. Generate Reports\n";
        cout << "2. Manage Staff\n";
        cout << "3. Exit Admin Panel\n";
        cout << "Enter Choice: ";
        cin >> choice;
        
        if(choice == 3) break;
        
        switch(choice) {
            case 1: generateReports(); break;
            case 2: 
                {
                    int sChoice;
                    cout << "\n--- Staff Management ---\n";
                    cout << "1. Add Staff\n2. List Staff\n3. Update Staff\n4. Remove Staff\n";
                    cout << "5. Mark Attendance\n6. Generate Salary Report\n";
                    cout << "Enter Choice: ";
                    cin >> sChoice;
                    switch(sChoice) {
                        case 1: staffManager.addStaff(); break;
                        case 2: staffManager.listStaff(); break;
                        case 3: staffManager.updateStaff(); break;
                        case 4: staffManager.removeStaff(); break;
                        case 5: staffManager.markAttendance(); break;
                        case 6: staffManager.generateSalaryReport(); break;
                        default: cout << "Invalid.\n";
                    }
                }
                break;
            default: cout << "Invalid Choice.\n";
        }
    }
}

void Hotel::generateReports() {
    int choice;
    while(true) {
        cout << "\n--- REPORTS ---\n";
        cout << "1. Revenue Report\n";
        cout << "2. Room Occupancy Report\n";
        cout << "3. Daily Bookings Report\n";
        cout << "4. Go Back\n";
        cout << "Enter Choice: ";
        cin >> choice;
        
        if(choice == 4) break;
        
        if(choice == 1) {
            cout << "\n[REVENUE REPORT]\n";
            cout << "Total Revenue Collected (Session): " << totalRevenue << endl;
        } 
        else if(choice == 2) {
            int occupied = 0;
            for(auto& r : rooms) if(r.getIsBooked()) occupied++;
            double percent = (occupied * 100.0) / rooms.size();
            cout << "\n[OCCUPANCY REPORT]\n";
            cout << "Total Rooms: " << rooms.size() << endl;
            cout << "Occupied: " << occupied << endl;
            cout << "Occupancy Rate: " << percent << "%\n";
        } 
        else if(choice == 3) {
            cout << "\n[DAILY BOOKINGS]\n";
            bool any = false;
            for(auto& r : rooms) {
                if(r.getIsBooked()) {
                    cout << "Booking ID: " << r.getBookingID() << " | Room: " << r.getRoomNumber() << " | Guest: " << r.getCustomerName() << endl; 
                    any = true;
                }
            }
            if(!any) cout << "No active bookings.\n";
        }
    }
}
