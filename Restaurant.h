#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

struct OrderItem {
    string itemName;
    int quantity;
    double price;
};

class Restaurant {
private:
    // Room Number -> List of Orders (Cart)
    // We treat this as "Confirmed Orders" for billing, but during "takeOrder" we'll use a temp cart logic or just append.
    // To support "View Cart/Cancel", we might need a more interactive session in takeOrder.
    // For simplicity: `roomOrders` stores finalized orders.
    map<int, vector<OrderItem>> roomOrders;
    
public:
    void takeOrder(int rNo);
    double getBill(int rNo);
};

#endif
