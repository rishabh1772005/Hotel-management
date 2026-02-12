#include "Restaurant.h"

void Restaurant::takeOrder(int rNo) {
    int choice;
    vector<OrderItem> currentCart;
    
    while(true) {
        cout << "\n================ RESTAURANT MENU ================\n";
        cout << "1.  Veg Thali         - 250\n";
        cout << "2.  Butter Chicken    - 350\n";
        cout << "3.  Paneer Tikka      - 280\n";
        cout << "4.  Fried Rice        - 180\n";
        cout << "5.  Noodles           - 150\n";
        cout << "-------------------------------------------------\n";
        cout << "6.  View Cart / Remove Item\n";
        cout << "7.  Finalize Order\n";
        cout << "8.  Cancel & Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        
        if (choice == 8) return;
        
        if (choice == 7) {
            if(currentCart.empty()) {
                cout << "Cart is empty!\n";
            } else {
                // Add to main orders
                for(auto& item : currentCart) {
                    roomOrders[rNo].push_back(item);
                }
                cout << "Order Placed Successfully! It will be added to your room bill.\n";
                return;
            }
        }
        else if (choice == 6) {
            if(currentCart.empty()) {
                cout << "Cart is Empty.\n";
            } else {
                cout << "\n--- Your Cart ---\n";
                double total = 0;
                for(int i=0; i<currentCart.size(); ++i) {
                    cout << (i+1) << ". " << currentCart[i].itemName << " x " << currentCart[i].quantity 
                         << " = " << (currentCart[i].price * currentCart[i].quantity) << endl;
                    total += (currentCart[i].price * currentCart[i].quantity);
                }
                cout << "Total Cart Value: " << total << endl;
                
                cout << "Enter Item Number to Remove (0 to Go Back): ";
                int removeIdx;
                cin >> removeIdx;
                if(removeIdx > 0 && removeIdx <= currentCart.size()) {
                    cout << "Removed " << currentCart[removeIdx-1].itemName << endl;
                    currentCart.erase(currentCart.begin() + (removeIdx-1));
                }
            }
        }
        else if (choice >= 1 && choice <= 5) {
            string name;
            double price;
            int qty;
            
            if(choice == 1) { name = "Veg Thali"; price = 250; }
            else if(choice == 2) { name = "Butter Chicken"; price = 350; }
            else if(choice == 3) { name = "Paneer Tikka"; price = 280; }
            else if(choice == 4) { name = "Fried Rice"; price = 180; }
            else if(choice == 5) { name = "Noodles"; price = 150; }
            
            cout << "Enter Quantity: ";
            cin >> qty;
            
            currentCart.push_back({name, qty, price});
            cout << qty << " x " << name << " added to cart.\n";
        } 
        else {
            cout << "Invalid Choice.\n";
        }
    }
}

double Restaurant::getBill(int rNo) {
    if (roomOrders.find(rNo) == roomOrders.end()) return 0;
    
    double total = 0;
    for (auto& item : roomOrders[rNo]) {
        total += (item.price * item.quantity);
    }
    return total;
}
