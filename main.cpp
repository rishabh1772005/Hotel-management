#include "Hotel.h"
#include <cstdlib> // For system("cls")

int main() {
    Hotel myHotel;
    int choice;

    string logo = R"(
  _   _       _       _   _                             
 | | | |     | |     | | | |                            
 | |_| | ___ | |_ ___| | | | __ ___   _____ _ __        
 |  _  |/ _ \| __/ _ \ | | |/ _` \ \ / / _ \ '_ \       
 | | | | (_) | ||  __/ |_| | (_| |\ V /  __/ | | |      
 \_| |_/\___/ \__\___|\___/ \__,_| \_/ \___|_| |_|      
)";

    while (true) {
        system("cls"); // Clear screen for a fresh menu view
        cout << logo << endl;
        cout << "==============================================\n";
        cout << "            WELCOME TO HOTEL HAVEN            \n";
        cout << "          135 Golden Avenue Jalandhar            \n";
        cout << "          Emergency Number: 8887699468                  \n";
        cout << "==============================================\n";
        cout << "1. Book A Room\n";
        cout << "2. Order Food\n";
        cout << "3. Room Services (Cleaning/Maintenance)\n";
        cout << "4. Room Gallery (View Photos)\n";
        cout << "5. Checkout (Bill Details)\n";
        cout << "6. Show All Rooms Status\n";
        cout << "7. Give Feedback\n";
        cout << "8. Search Booking (Name/Room/Mobile)\n";
        cout << "9. Admin Panel (Staff/Reports)\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Handle input failure to prevent infinite loops if char entered
        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1; 
        }

        switch (choice) {
            case 1:
                myHotel.bookRoom();
                system("pause"); 
                break;
            case 2:
                myHotel.orderFood();
                system("pause");
                break;
            case 3:
                myHotel.manageServices();
                system("pause");
                break;
            case 4:
                myHotel.showGallery();
                system("pause");
                break;
            case 5:
                myHotel.checkOut();
                system("pause");
                break;
            case 6:
                myHotel.showDashboard(); // Updated to Dashboard
                system("pause");
                break;
            case 7:
                myHotel.collectFeedback();
                system("pause");
                break;
            case 8:
                myHotel.searchBooking();
                system("pause");
                break;
            case 9:
                myHotel.adminPanel();
                system("pause");
                break;
            case 10:
                cout << "Exiting... Thank you for visiting Hotel Haven!\n";
                return 0;
            default:
                cout << "Invalid choice! Please try again.\n";
                system("pause");
        }
    }

    return 0;
}
