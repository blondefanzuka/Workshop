#pragma once

#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <random>
#include <algorithm>
#include <iomanip>

using namespace std;
// Stores the information and actions for each kingdom
class Kingdom {
public:
    enum class RulerStrategy { AGGRESSIVE, DIPLOMATIC, ECONOMIC };
private:
    string kingdomName = "";
    int population = 1;
    double resources = 0;
    int armyStrength = 0;
    int level = 0;
    bool isConquered = 0;
    vector<string> conqueredKingdoms;
    RulerStrategy strategy;
    static set<string> globalKingdomNames; // used to check duplicate names
    
    // Helper functions for population growth and battles
    void calculateLevel(int oldPopulation);
    void addResources(int oldPopulation);
    void armyStrengthIncrement();
    
    double strategyBonus() const;
    void afterWar(double lossPercent);
public:
    Kingdom(const string& kingdomName, int population = 1, double resources = 0, int armyStrength = 0, 
        int level = 1, bool isConquered = false, RulerStrategy strategy = RulerStrategy::ECONOMIC);
    Kingdom(const Kingdom& other);
    Kingdom& operator=(const Kingdom& other);
    ~Kingdom();

    void changeName(const string& newName);
    void addPopulation(int amount);
    
    // Save the kingdom and read its information back from a file
    void saveToFile(const string& filename) const;
    void loadFromFile(const string& filename);

    void Fight(Kingdom& enemy);
    void printInfo() const;
    
    // Merge two kingdoms or compare their strength
    Kingdom operator+(const Kingdom& other) const;
    bool operator==(const Kingdom& other) const;
    
};
