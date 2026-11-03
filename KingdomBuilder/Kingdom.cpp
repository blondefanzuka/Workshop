#include "Kingdom.h"
// All kingdom objects share this set of used names
set<string> Kingdom::globalKingdomNames;
Kingdom::Kingdom(const string &kingdomName, int population, double resources,
                 int armyStrength, int level, bool isConquered, RulerStrategy strategy)
    : kingdomName{kingdomName}, population{population}, resources{resources},
      armyStrength{armyStrength}, level{level}, isConquered{isConquered}, strategy{strategy} {
    // Make sure the starting values are valid
    if (kingdomName.empty() || population < 1 || resources < 0 || armyStrength < 0 || level < 1)
        throw invalid_argument("Invalid kingdom atributes");
    if (!globalKingdomNames.insert(kingdomName).second)
        throw runtime_error("Kingdom name " + kingdomName + "already exists");
}
// Give copies their own names
Kingdom::Kingdom(const Kingdom &other)
    : kingdomName{other.kingdomName + " Copy"}, population{other.population},
      resources{other.resources}, armyStrength{other.armyStrength},
      level{other.level}, isConquered{other.isConquered},
      conqueredKingdoms{other.conqueredKingdoms}, strategy{other.strategy} {
    // Add a number if another copy already has this name
    int number = 2;
    while (globalKingdomNames.count(kingdomName)) {
        kingdomName = other.kingdomName + " Copy " + to_string(number);
        number++;
    }
    globalKingdomNames.insert(kingdomName);
}

// Copy everything except the name
Kingdom& Kingdom::operator=(const Kingdom &other) {
    if (this != &other) {
        population = other.population;
        resources = other.resources;
        armyStrength = other.armyStrength;
        level = other.level;
        isConquered = other.isConquered;
        conqueredKingdoms = other.conqueredKingdoms;
        strategy = other.strategy;
    }
    return *this;
}

// Remove the name once the kingdom object is gone
Kingdom::~Kingdom() {
    if (!kingdomName.empty())
        globalKingdomNames.erase(kingdomName);
}

void Kingdom::changeName(const string &newKingdomName) {
    if (isConquered == true)
        throw runtime_error("A conquered kingdom can not be renamed");
    if (newKingdomName.empty())
        throw invalid_argument("The kingdom name can not be empty");
    if (newKingdomName == kingdomName)
        return;
    // First check and register the new name
    if (!globalKingdomNames.insert(newKingdomName).second)
        throw runtime_error("A kingdom with this name already exists");
    globalKingdomNames.erase(kingdomName);
    kingdomName = newKingdomName;
}

// Each full group of 500 people adds one level
void Kingdom::calculateLevel(int oldPopulation) {
    level += population / 500 - oldPopulation / 500;
}
void Kingdom::addResources(int oldPopulation) {
    // Count how many 500 population marks we passed
    int increase = population / 500 - oldPopulation / 500;
    resources += increase * 50;
}

// A bigger population and level increase the army strength
void Kingdom::armyStrengthIncrement() {
    armyStrength += level * level + population / 100;
}

void Kingdom::addPopulation(int amount) {
    if (isConquered)
        throw runtime_error("A conquered kingdom cannot recruit population");
    if (amount <= 0)
        throw invalid_argument("Population increase must be positive");

    // Keep the old value to check how much the population grew
    int oldPopulation = population;
    population += amount;
    calculateLevel(oldPopulation);
    addResources(oldPopulation);
    armyStrengthIncrement();
}
// Different ruler strategies give different bonuses in combat
double Kingdom::strategyBonus() const {
    switch (strategy) {
    case RulerStrategy::AGGRESSIVE:
        return 1.4;
    case RulerStrategy::DIPLOMATIC:
        return 1.6;
    case RulerStrategy::ECONOMIC:
        return 1.1;
    default:
        return 1;
    }
}
void Kingdom::afterWar(double lossPercent) {
    // The population should never go below 1
    population = max(1, static_cast<int>(population * (1 - lossPercent)));
    resources *= 1 - lossPercent;
}

void Kingdom::Fight(Kingdom &enemy) {
    if (this == &enemy)
        throw invalid_argument("A kingdom can't fight itself");
    if (isConquered || enemy.isConquered)
        throw runtime_error("Conquered kingdoms can't eneter a fight");

    // Random strength and losses for each fight
    static mt19937 rng(random_device{}());
    uniform_real_distribution<double> combatStrength(0.8, 1.2);
    uniform_real_distribution<double> warLoss(0.15, 0.30);

    // Calculate both kingdoms strength for this battle
    double power = armyStrength + level * combatStrength(rng) * strategyBonus();
    double enemyPower = enemy.armyStrength + enemy.level * combatStrength(rng) * enemy.strategyBonus();

    Kingdom *winnerKingdom;
    Kingdom *loserKingdom;
    if (power >= enemyPower) {
        winnerKingdom = this;
        loserKingdom = &enemy;
    } else {
        winnerKingdom = &enemy;
        loserKingdom = this;
    }

    // Save who was defeated and add their level to the winner
    winnerKingdom->conqueredKingdoms.push_back(loserKingdom->kingdomName);
    winnerKingdom->level += loserKingdom->level;

    // The defeated kingdom loses its army and resources
    loserKingdom->isConquered = true;
    loserKingdom->armyStrength = 0;
    loserKingdom->population = 1;
    loserKingdom->resources = 0;

    double loss = warLoss(rng);
    winnerKingdom->afterWar(loss);

    cout << winnerKingdom->kingdomName << " has defeated " << loserKingdom->kingdomName << endl;
    cout << "The loss after the war is " << loss * 100 << endl;
}

Kingdom Kingdom::operator+(const Kingdom &other) const {
    if (this == &other)
        throw invalid_argument("A kingdom cannot merge with itself.");
    if (isConquered || other.isConquered)
        throw runtime_error("Conquered kingdoms cannot form alliances.");

    // The alliance combines the values of both kingdoms
    string newName = kingdomName + " + " + other.kingdomName + " Alliance";
    int newPopulation = population + other.population;
    double newResources = resources + other.resources;
    int newStrength = armyStrength + other.armyStrength;
    int newLevel = level + other.level;

    return Kingdom(newName, newPopulation, newResources, newStrength, newLevel, 0, strategy);
}
bool Kingdom::operator==(const Kingdom &other) const {
    return armyStrength == other.armyStrength && level == other.level;
}
void Kingdom::saveToFile(const string &filename) const {
    ofstream out(filename);
    if (!out)
        throw runtime_error("Could not open the file " + filename);
    // Save each value on its own line so it can be loaded later
    out << kingdomName << endl
        << "Population: " << population << endl
        << "Resources: " << setprecision(17) << resources << endl
        << "Army strength: " << armyStrength << endl
        << "Level: " << level << endl
        << "Conquered: " << boolalpha << isConquered << endl
        << "Ruler strategy: ";
    switch (strategy) {
    case RulerStrategy::AGGRESSIVE:
        out << "AGGRESSIVE" << endl;
        break;
    case RulerStrategy::DIPLOMATIC:
        out << "DIPLOMATIC" << endl;
        break;
    case RulerStrategy::ECONOMIC:
        out << "ECONOMIC" << endl;
        break;
    }
    out << "Conquered kingdom count: " << conqueredKingdoms.size() << endl;
    out << "Conquered kingdoms:" << endl;
    for (auto &name : conqueredKingdoms)
        out << name << endl;
}
void Kingdom::loadFromFile(const string &filename) {
    ifstream in(filename);
    if (!in)
        throw runtime_error("Could not open the file " + filename);

    string loadedName, strategyName, skip;
    int loadedPopulation, loadedArmy, loadedLevel, count;
    double loadedResources;
    bool loadedConquered;

    // Read the kingdom information
    getline(in, loadedName);

    // Skip the labels in the file and read the actual values
    in >> skip >> loadedPopulation;
    in >> skip >> loadedResources;
    in >> skip >> skip >> loadedArmy;
    in >> skip >> loadedLevel;
    in >> skip >> boolalpha >> loadedConquered;
    in >> skip >> skip >> strategyName;
    in >> skip >> skip >> skip >> count;

    if (!in) 
        throw runtime_error("Invalid save file");
    
    // Validate loaded information
    if (loadedName.empty() || loadedPopulation < 1 || loadedResources < 0 ||loadedArmy < 0 || loadedLevel < 1 || count < 0)
        throw runtime_error("Invalid kingdom data");

    if (loadedConquered && loadedArmy != 0)
        throw runtime_error("Conquered kingdoms cannot have an army");

    // Convert the strategy string into an enum
    RulerStrategy loadedStrategy;
    if (strategyName == "AGGRESSIVE")
        loadedStrategy = RulerStrategy::AGGRESSIVE;
    else if (strategyName == "DIPLOMATIC")
        loadedStrategy = RulerStrategy::DIPLOMATIC;
    else if (strategyName == "ECONOMIC")
        loadedStrategy = RulerStrategy::ECONOMIC;
    else
        throw runtime_error("Invalid ruler strategy");

    // Read conquered kingdoms
    vector<string> loadedKingdoms;

    in.ignore(1000, '\n');
    getline(in, skip);

    for (int i = 0; i < count; i++) {
        string name;
        if (!getline(in, name) || name.empty())
            throw runtime_error("Invalid conquered kingdom list");
        loadedKingdoms.push_back(name);
    }

    // Update the global names set
    // Only change the registered name if it differs from the current one
    if (loadedName != kingdomName) {
        if (!globalKingdomNames.insert(loadedName).second)
            throw runtime_error("Kingdom name already exists");

        kingdomName.swap(loadedName);
        globalKingdomNames.erase(loadedName);
    }

    // Update the kingdom attributes
    population = loadedPopulation;
    resources = loadedResources;
    armyStrength = loadedArmy;
    level = loadedLevel;
    isConquered = loadedConquered;
    strategy = loadedStrategy;
    conqueredKingdoms = loadedKingdoms;
}

// Print the kingdom's information 
void Kingdom::printInfo() const {
    string strategyName;
    switch (strategy) {
        case RulerStrategy::AGGRESSIVE:
            strategyName = "AGGRESSIVE";
            break;
        case RulerStrategy::DIPLOMATIC:
            strategyName = "DIPLOMATIC";
            break;
        case RulerStrategy::ECONOMIC:
            strategyName = "ECONOMIC";
            break;
    }

    cout << "Kingdom: " << kingdomName << endl
              << "Population: " << population << endl
              << "Resources: " << resources << endl
              << "Army strength: " << armyStrength << endl
              << "Level: " << level << endl
              << "Strategy: " << strategyName << endl
              << "Conquered: " << boolalpha << isConquered << endl
              << "Defeated kingdoms: ";
    if (conqueredKingdoms.empty()) 
        cout << "none";
    else {
        for (const string& name : conqueredKingdoms) {
            cout << name << " ";
        }
    }
    cout << endl;
}