//Made by Shaun McCauley
//I pledge my honor that I have abided by the Stevens Honor System 

#include <iostream>
#include <fstream>
#include <string>
using namespace std; 

class VendingMachine{
    public: 

    //water variables
    float waterPrice = 2; 
    int waterAmt = 10;
    //sprite variables
    float spritePrice = 3; 
    int spriteAmt = 15; 
    //coke variables 
    float cokePrice = 2.50;  
    int cokeAmt = 12; 
    //fanta variables
    float fantaPrice = 4; 
    int fantaAmt = 17;

    //user variables
    float userMoney; 

    //admin password
    string adminPassword = "shaun";

    //declare item functions
    void dispenseWater(){
    }
    void dispenseSprite(){
    }
    void dispenseCoke(){
    }
    void dispenseFanta(){
    }

    //view stock and price
    void ViewPriceAndStock(){
        cout << "(1) Water - Price: $" << waterPrice << " - Stock: " << waterAmt << endl;
        cout << "(2) Sprite - Price: $" << spritePrice << " - Stock: " << spriteAmt << endl;
        cout << "(3) Coca-Cola - Price: $" << cokePrice << " - Stock: " << cokeAmt << endl;
        cout << "(4) Fanta - Price: $" << fantaPrice << " - Stock: " << fantaAmt << endl;
    }

    //add transaction to log file
    void addTransaction(string item){
        ofstream logFile;
        logFile.open("transactions.txt", ios::app);
        logFile << item << endl;
        logFile.close();
    }

    //view transaction logs from file
    void viewTransactionLogs(){
        ifstream logFile;
        logFile.open("transactions.txt");
        
        if(!logFile){
            cout << "\nNo transactions yet." << endl;
            return;
        }

        cout << "\n--- Transaction Log ---" << endl;
        string line;
        int count = 1;
        while(getline(logFile, line)){
            cout << count << ". " << line << endl;
            count++;
        }
        cout << "Total transactions: " << (count - 1) << endl;
        
        logFile.close();
    }

    //clear transaction logs
    void clearTransactionLogs(){
        string confirm;
        cout << "\nAre you sure you want to clear all transaction logs? (yes/no): ";
        cin >> confirm;
        
        if(confirm == "yes"){
            ofstream logFile;
            logFile.open("transactions.txt", ios::out);
            logFile.close();
            cout << "Transaction logs cleared successfully." << endl;
        }else{
            cout << "Clear operation cancelled." << endl;
        }
    }

    //restock items
    void restockItems(){
        int choice;
        int amount;
        
        cout << "\n--- Restock Menu ---" << endl;
        cout << "(1) Water - Current Stock: " << waterAmt << endl;
        cout << "(2) Sprite - Current Stock: " << spriteAmt << endl;
        cout << "(3) Coca-Cola - Current Stock: " << cokeAmt << endl;
        cout << "(4) Fanta - Current Stock: " << fantaAmt << endl;
        cout << "Which item would you like to restock? ";
        cin >> choice;

        cout << "How many would you like to add? ";
        cin >> amount;

        switch(choice){
            case 1:
                waterAmt += amount;
                cout << "Added " << amount << " Water. New stock: " << waterAmt << endl;
                break;
            case 2:
                spriteAmt += amount;
                cout << "Added " << amount << " Sprite. New stock: " << spriteAmt << endl;
                break;
            case 3:
                cokeAmt += amount;
                cout << "Added " << amount << " Coca-Cola. New stock: " << cokeAmt << endl;
                break;
            case 4:
                fantaAmt += amount;
                cout << "Added " << amount << " Fanta. New stock: " << fantaAmt << endl;
                break;
            default:
                cout << "Invalid selection." << endl;
                break;
        }
    }

    //admin mode
    void adminMode(){
        string password;
        cout << "\nEnter admin password (Hint: project creator's first name, all lowercase!):";
        cin >> password;

        if(password != adminPassword){
            cout << "Incorrect password. Access denied." << endl;
            return;
        }

        cout << "\n*** Admin Mode Activated ***" << endl;
        
        while(true){
            int adminChoice;
            cout << "\nAdmin Menu:" << endl;
            cout << "(1) Restock Items" << endl;
            cout << "(2) View Transaction Logs" << endl;
            cout << "(3) Clear Transaction Logs" << endl;
            cout << "(4) Exit Admin Mode" << endl;
            cout << "Enter choice: ";
            cin >> adminChoice;

            switch(adminChoice){
                case 1:
                    restockItems();
                    break;
                case 2:
                    viewTransactionLogs();
                    break;
                case 3:
                    clearTransactionLogs();
                    break;
                case 4:
                    cout << "Exiting admin mode." << endl;
                    return;
                default:
                    cout << "Invalid choice." << endl;
                    break;
            }
        }
    }

    //buy functions
    void buy(){
        int x; 
        string confirm;

        cout << "Hello! What would you like to buy? \n(1)Water\n(2)Sprite\n(3)Coca-Cola\n(4)Fanta" << endl;
        cin >> x; 

        switch(x){
            case 1: 
                cout << "Are you sure you'd like to purchase Water? (yes/no): ";
                cin >> confirm;
                if(confirm == "no"){
                    cout << "Returning to main menu." << endl;
                    break;
                }
                if(waterAmt == 0){
                    cout << "Sorry, water is currently out of stock. You will be refunded $" << waterPrice << "." << endl;
                }else if (userMoney < waterPrice){ 
                    cout << "Insufficient funds. " << "You need $" << waterPrice-userMoney << " more to purchase this item." << endl;
                }else{
                    waterAmt -= 1;
                    userMoney = userMoney - waterPrice;
                    cout << "You bought one water, it was $" << waterPrice << ". Stay hydrated!" << endl; 
                    cout << "Your change is $" << userMoney << "." << endl;
                    addTransaction("Water purchased for $2.00");
                    dispenseWater();
                }
                break; 

            case 2:
                cout << "Are you sure you'd like to purchase Sprite? (yes/no): ";
                cin >> confirm;
                if(confirm == "no"){
                    cout << "Returning to main menu." << endl;
                    break;
                }
                if(spriteAmt == 0){
                    cout << "Sorry, Sprite is currently out of stock. You will be refunded $" << spritePrice << "." << endl; 
                }else if (userMoney < spritePrice){
                    cout << "Insufficient funds. " << "You need $" << spritePrice-userMoney << " more to purchase this item." << endl;
                }else{
                    spriteAmt -= 1;
                    userMoney = userMoney - spritePrice; 
                    cout << "You bought one Sprite, it was $" << spritePrice << ". Enjoy!" << endl; 
                    cout << "Your change is $" << userMoney << "." << endl;
                    addTransaction("Sprite purchased for $3.00");
                    dispenseSprite();
                }
                break;

            case 3:
                cout << "Are you sure you'd like to purchase Coca-Cola? (yes/no): ";
                cin >> confirm;
                if(confirm == "no"){
                    cout << "Returning to main menu." << endl;
                    break;
                }
                if(cokeAmt == 0){
                    cout << "Sorry, Coca-Cola is currently out of stock. You will be refunded $" << cokePrice << "." << endl;
                }else if (userMoney < cokePrice){
                    cout << "Insufficient funds. " << "You need $" << cokePrice-userMoney << " more to purchase this item." << endl;
                }else{
                    cokeAmt -= 1;
                    userMoney = userMoney - cokePrice; 
                    cout << "You bought one Coca-Cola, it was $" << cokePrice << ". Enjoy!" << endl; 
                    cout << "Your change is $" << userMoney << "." << endl;
                    addTransaction("Coca-Cola purchased for $2.50");
                    dispenseCoke();
                }
                break; 

            case 4:
                cout << "Are you sure you'd like to purchase Fanta? (yes/no): ";
                cin >> confirm;
                if(confirm == "no"){
                    cout << "Returning to main menu." << endl;
                    break;
                }
                if(fantaAmt == 0){
                    cout << "Sorry, Fanta is currently out of stock. You will be refunded $" << fantaPrice << "." << endl; 
                }else if (userMoney < fantaPrice){
                    cout << "Insufficient funds. " << "You need $" << fantaPrice-userMoney << " more to purchase this item." << endl;
                }else{
                    fantaAmt -= 1;
                    userMoney = userMoney - fantaPrice; 
                    cout << "You bought one Fanta, it was $" << fantaPrice << ". Enjoy!" << endl; 
                    cout << "Your change is $" << userMoney << "." << endl;
                    addTransaction("Fanta purchased for $4.00");
                    dispenseFanta();
                }
                break;
            
            default:
                cout << "Invalid selection." << endl;
                break;
        }
    }
};

//main function implementation
int main (){
    VendingMachine Babbio;
    cout << "Hello, welcome to Shaun McCauley's ENGR 116 Final Project." << endl; 
    cout << "Please enter in how much money you have: " << endl;
    cin >> Babbio.userMoney;

    while(true){
        int choice1;
        cout << "\nWhich would you like to do? \n(1) Purchase item\n(2) View Price and Stock\n(3) Enter Admin Mode\nEntering any other symbol will terminate this loop." << endl; 
        cin >> choice1; 
        
        switch(choice1){
            case 1:
            {
                Babbio.buy(); 
                break; 
            }
            case 2:
            {
                Babbio.ViewPriceAndStock();
                break;
            }
            case 3:
            {
                Babbio.adminMode();
                break;
            }
            default:
            {
                cout << "Invalid input. Exiting program." << endl; 
                exit(1);  
            }
        }
    }
}