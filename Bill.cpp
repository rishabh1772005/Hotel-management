#include "Bill.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

double Bill::calculateGST(double amount) {
    if (amount < 2500) {
        return amount * 0.12; // 12%
    } else {
        return amount * 0.18; // 18%
    }
}

double Bill::applyDiscount(double amount, string coupon) {
    if (coupon == "NEWUSER10") {
        return amount * 0.10; // 10% Off
    }
    if (coupon == "FESTIVE20") {
        return amount * 0.20; // 20% Off
    }
    return 0.0;
}

double Bill::checkLoyaltyDiscount(double amount, string membershipType) {
    if (membershipType == "Platinum") return amount * 0.25; // 25%
    if (membershipType == "Gold") return amount * 0.15;     // 15%
    if (membershipType == "Silver") return amount * 0.05;   // 5%
    return 0.0;
}

void Bill::generateInvoice(Room& room, double roomCost, double foodCost, double discount, double tax, double finalTotal, string paymentMethod) {
    string filename = "Invoice_Room_" + to_string(room.getRoomNumber()) + ".txt";
    ofstream out(filename);
    
    if (out.is_open()) {
        out << "========================================\n";
        out << "           HOTEL HAVEN INVOICE          \n";
        out << "========================================\n";
        out << "Booking ID:     " << room.getBookingID() << "\n";
        out << "Room Number:    " << room.getRoomNumber() << "\n";
        out << "Guest Name:     " << room.getCustomerName() << "\n";
        out << "Type: " << room.getType() << " / " << room.getAcType() << " / " << room.getBedType() << "\n";
        out << "----------------------------------------\n";
        out << "Room Charge:    INR " << fixed << setprecision(2) << roomCost << "\n";
        out << "Food Bill:      INR " << foodCost << "\n";
        out << "Subtotal:       INR " << (roomCost + foodCost) << "\n";
        out << "Discount:      -INR " << discount << "\n";
        out << "Tax (GST):     +INR " << tax << "\n";
        out << "----------------------------------------\n";
        out << "GRAND TOTAL:    INR " << finalTotal << "\n";
        out << "----------------------------------------\n";
        out << "Payment Mode:   " << paymentMethod << "\n";
        out << "Thank you for staying with us!\n";
        out << "========================================\n";
        out.close();
        
        cout << "\n[Invoice Generated]: Saved as " << filename << endl;
    } else {
        cout << "[Error]: Could not generate invoice file.\n";
    }
}
