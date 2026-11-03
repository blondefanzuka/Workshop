#include "Kingdom.h"
int main() {
    try {
        string georgiaName = "Georgia";
        string germanyName = "Germany";
        string franceName = "France";
        string italyName = "Italy";

        // Create four kingdoms with different starting values
        Kingdom georgia(georgiaName, 1200, 1000, 200, 3, false, Kingdom::RulerStrategy::AGGRESSIVE);
        Kingdom germany(germanyName, 900, 800, 150, 2, false, Kingdom::RulerStrategy::DIPLOMATIC);
        Kingdom france(franceName, 700, 600, 100, 2, false, Kingdom::RulerStrategy::ECONOMIC);
        Kingdom italy(italyName, 500, 300, 50, 1, false, Kingdom::RulerStrategy::AGGRESSIVE);

        // Show the starting values
        cout << "Initial kingdoms:" << endl;
        georgia.printInfo();
        cout << endl;
        germany.printInfo();
        cout << endl;
        france.printInfo();
        cout << endl;
        italy.printInfo();
        cout << endl;

        // Check how adding population affects the kingdom
        cout << "Adding 1000 people to Georgia:" << endl;
        georgia.addPopulation(1000);
        georgia.printInfo();
        cout << endl;

        // Test the == operator
        cout << "Comparing Georgia and Germany:" << endl;
        if (georgia == germany)
            cout << "The kingdoms have the same army strength and level" << endl;
        else
            cout << "The kingdoms have different army strengths or levels" << endl;
        cout << endl;

        // Merge two kingdoms
        cout << "Creating an alliance between Georgia and Germany:" << endl;
        Kingdom alliance = georgia + germany;
        alliance.printInfo();
        cout << endl;

        // Fight and show the alliance after the battle
        cout << "The alliance fights Italy:" << endl;
        alliance.Fight(italy);
        alliance.printInfo();
        cout << endl;

        cout << "Saving the alliance:" << endl;
        string filename = "kingdom_save.txt";
        alliance.saveToFile(filename);
        cout << "Saved to " << filename << endl;
        cout << endl;

        // Change some values to show that loading restores the saved ones
        cout << "Changing the alliance before loading:" << endl;
        alliance.changeName("New Alliance");
        alliance.addPopulation(500);
        alliance.printInfo();
        cout << endl;

        cout << "Loading the saved alliance:" << endl;
        alliance.loadFromFile(filename);
        alliance.printInfo();
        cout << endl;

        // Try a few invalid operations
        cout << "Testing duplicate kingdom names:" << endl;
        try {
            Kingdom duplicate(georgiaName, 500, 200, 50, 1, false, Kingdom::RulerStrategy::ECONOMIC);
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
        cout << endl;

        cout << "Testing invalid population:" << endl;
        try {
            france.addPopulation(-727);
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
        cout << endl;

        cout << "Trying to rename a conquered kingdom:" << endl;
        try {
            italy.changeName("New Italy");
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}