#ifndef BILL_H
#define BILL_H

#include "Room.h"
#include <string>

using namespace std;

class Bill {
public:
    static double calculateGST(double amount);
    static double applyDiscount(double amount, string coupon);
    static double checkLoyaltyDiscount(double amount, string membershipType); // New Method
    static void generateInvoice(Room& room, double roomCost, double foodCost, double discount, double tax, double finalTotal, string paymentMethod);
};

#endif
