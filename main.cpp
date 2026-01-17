#include "Database.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

std::string generateKey(int length = 10) {
    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::string key;
    
    srand(time(nullptr));
    for (int i = 0; i < length; i++) {
        key += chars[rand() % (sizeof(chars) - 1)];
    }
    
    return key;
}

int main() {
    Database db;

    if (!db.connect("localhost", "sap_user", "33127123Saka.", "sapdb"))
        return 1;

    int choice;
    
    do {
        std::cout << "TEST SAP DB\n";
        std::cout << "1. Add user\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string name, key;
                std::cout << "Enter name: ";
                std::cin >> name;
                std::cout << "Enter key (or 'auto' for auto-generate): ";
                std::cin >> key;
                
                if (key == "auto") {
                    key = generateKey();
                    std::cout << "Generated key: " << key << "\n";
                }
                
                db.addUser(name, key);
                break;
            }
            case 0:
                std::cout << "Exiting...\n";
                break;
            default:
                std::cout << "Invalid choice!\n";
        }
        
    } while (choice != 0);

    return 0;  
}