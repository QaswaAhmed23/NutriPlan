
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <ctime>
 
using namespace std;
 
struct GroceryItem {
    string name;
    string category;
    string unit;
    double price;
    double weeklyNeed;
 
    double calories;
    string allergen;
    bool   isMeat;
 
    bool   allowed;
    double multiplier;
    double buyAmount;
    double buyCost;
};
 
struct UserPlan {
    int    adults;
    int    children;
    int    people;
    double adultEquivalent;
    int    days;
    string planName;
    double budget;
    double snackCost;
    double moneyLeft;
};

const int    MAX_ITEMS         = 100;
const int    NUM_DEFAULT_ITEMS = 31;
const int    NUM_ESSENTIALS    = 12;
const int    NUM_CATEGORIES    = 7;
const int    NUM_ALLERGENS     = 5;
const double SNACK_LIMIT_PERCENT = 15;
const double CHILD_FACTOR      = 0.6;
const double ATTA_PER_ROTI     = 0.04;
const double RICE_PER_PLATE    = 0.075;
const string RATES_FILE  = "rates.txt";
const string CUSTOM_FILE = "custom_items.txt";
const string LIST_FILE   = "shopping_list.txt";
const long long ONE_YEAR = 365LL * 24 * 60 * 60;

const string CATEGORIES[NUM_CATEGORIES] =
    {"Grains", "Vegetables", "Protein", "Dairy", "Fruits", "Other", "Snacks"};

const string ALLERGENS[NUM_ALLERGENS] =
    {"gluten", "dairy", "eggs", "nuts", "fish"};

const string ALLERGEN_INFO[NUM_ALLERGENS] =
    {"gluten (atta, bread, pasta, biscuits)", "dairy (milk, yogurt, cheese, chocolate)",
     "eggs", "nuts (peanuts, nimko)", "fish"};

GroceryItem items[MAX_ITEMS] = {

    {"Atta",      "Grains",     "kg",      130,  0,      3400,     "gluten", false},
    {"Rice",      "Grains",     "kg",      350,  0,      3600,     "none",   false},
    {"Lentils",   "Protein",    "kg",      300,  0.28,   3500,     "none",   false},
    {"Oil",       "Other",      "litre",   550,  0.28,   8800,     "none",   false},
    {"Onions",    "Vegetables", "kg",      150,  0.40,    400,     "none",   false},
    {"Potatoes",  "Vegetables", "kg",      100,  0.55,    770,     "none",   false},
    {"Tomatoes",  "Vegetables", "kg",      150,  0.35,    180,     "none",   false},
    {"Milk",      "Dairy",      "litre",   220,  1.75,    650,     "dairy",  false},
    {"Eggs",      "Protein",    "dozen",   350,  0.30,    850,     "eggs",   false},
    {"Chicken",   "Protein",    "kg",      650,  0.25,   2400,     "none",   true },
    {"Sugar",     "Other",      "kg",      160,  0.25,   3870,     "none",   false},
    {"Tea",       "Other",      "kg",     2000,  0.035,     0,     "none",   false},
    {"Chickpeas", "Protein",    "kg",      280,  0.10,   3600,     "none",   false},
    {"Yogurt",    "Dairy",      "kg",      250,  0.35,    600,     "dairy",  false},
    {"Bread",     "Grains",     "loaf",    180,  0.25,   1100,     "gluten", false},
    {"Spinach",   "Vegetables", "kg",      120,  0.20,    230,     "none",   false},
    {"Carrots",   "Vegetables", "kg",      120,  0.20,    410,     "none",   false},
    {"Bananas",   "Fruits",     "dozen",   200,  0.50,   1260,     "none",   false},
    {"Apples",    "Fruits",     "kg",      350,  0.40,    520,     "none",   false},
    {"Beef",      "Protein",    "kg",     1400,  0.12,   2500,     "none",   true },
    {"Fish",      "Protein",    "kg",     1000,  0.08,   1200,     "fish",   true },
    {"Pasta",     "Grains",     "kg",      600,  0.05,   3700,     "gluten", false},
    {"Cheese",    "Dairy",      "kg",     2400,  0.035,  4000,     "dairy",  false},
    {"Peanuts",   "Other",      "kg",     1200,  0.035,  5700,     "nuts",   false},

    {"Chips",     "Snacks",     "pack",    100,  1.00,    500,     "none",   false},
    {"Biscuits",  "Snacks",     "pack",     80,  1.00,    450,     "gluten", false},
    {"Chocolate", "Snacks",     "bar",     250,  1.00,    500,     "dairy",  false},
    {"SoftDrink", "Snacks",     "bottle",  220,  0.50,    600,     "none",   false},
    {"Nimko",     "Snacks",     "pack",    200,  0.50,   1300,     "nuts",   false},
    {"IceCream",  "Snacks",     "litre",   600,  0.25,   2000,     "dairy",  false},
    {"Juice",     "Snacks",     "litre",   350,  0.50,    450,     "none",   false}
};
int itemCount = NUM_DEFAULT_ITEMS;

string toLowerCase(string word) {
    int length = word.length();
    for (int i = 0; i < length; i++) {
        if (word[i] >= 'A' && word[i] <= 'Z') {
            word[i] = word[i] + 32;
        }
    }
    return word;
}

double roundAmount(double amount, string unit) {
    if (amount <= 0) return 0;

    if (unit == "pack" || unit == "bar" || unit == "bottle" || unit == "loaf") {
        return ceil(amount);
    }
    if (unit == "dozen") {
        return ceil(amount * 2) / 2;
    }
    if (amount < 1) {
        return ceil(amount * 20 - 0.001) / 20;
    }
    if (amount < 5) {
        return ceil(amount * 4 - 0.001) / 4;
    }
    if (amount < 10) {
        return floor(amount * 2 + 0.5) / 2;
    }
    return floor(amount + 0.5);
}

bool isSnack(int i) {
    return items[i].category == "Snacks";
}

void quitIfInputClosed() {
    if (cin.eof()) {
        cout << "\n\n  Input closed. Goodbye!\n\n";
        exit(0);
    }
}

int readInt(string message, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << message;
        cin >> value;
        quitIfInputClosed();
        if (cin.fail() || value < minValue || value > maxValue) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "   >> Please enter a number from " << minValue
                 << " to " << maxValue << ".\n";
        } else {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

double readDouble(string message, double minValue) {
    double value;
    while (true) {
        cout << message;
        cin >> value;
        quitIfInputClosed();
        if (cin.fail() || value < minValue) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "   >> Please enter a number (" << minValue << " or more).\n";
        } else {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}
string readWord(string message) {
    string word;
    cout << message;
    cin >> word;
    quitIfInputClosed();
    cin.ignore(1000, '\n');
    return word;
}

bool askYesNo(string question) {
    while (true) {
        string answer = toLowerCase(readWord(question + " (y/n): "));
        if (answer == "y" || answer == "yes") return true;
        if (answer == "n" || answer == "no")  return false;
        cout << "   >> Please type y or n.\n";
    }
}

void printLine(char symbol, int length) {
    for (int i = 0; i < length; i++) {
        cout << symbol;
    }
    cout << endl;
}

void printTitle(string title) {
    cout << endl;
    printLine('=', 62);
    cout << "   " << title << endl;
    printLine('=', 62);
}

void printWarning(string message) {
    cout << endl;
    printLine('!', 62);
    cout << "  WARNING: " << message << endl;
    printLine('!', 62);
}

void pressEnterToContinue() {
    cout << "\nPress Enter to continue...";
    cin.get();
    quitIfInputClosed();
}

int findItem(string name) {
    for (int i = 0; i < itemCount; i++) {
        if (toLowerCase(items[i].name) == toLowerCase(name)) {
            return i;
        }
    }
    return -1;
}

void saveRates() {
    ofstream file(RATES_FILE);
    if (!file) {
        cout << "   >> Error: could not save " << RATES_FILE << endl;
        return;
    }
    file << time(0) << endl;
    for (int i = 0; i < itemCount; i++) {
        file << items[i].name << " " << items[i].price << endl;
    }
    file.close();
    cout << "   Rates saved.\n";
}

void showRates() {
    printTitle("ALL ITEMS AND RATES (Rs)");
    for (int c = 0; c < NUM_CATEGORIES; c++) {
        cout << "\n  [" << CATEGORIES[c] << "]\n";
        for (int i = 0; i < itemCount; i++) {
            if (items[i].category == CATEGORIES[c]) {
                cout << "     " << left << setw(12) << items[i].name << right
                     << "Rs " << setw(8) << items[i].price
                     << "  per " << items[i].unit;
                if (i >= NUM_DEFAULT_ITEMS) cout << "   (custom)";
                cout << endl;
            }
        }
    }
    printLine('-', 62);
}

void updateAllRates() {
    printTitle("UPDATE ALL RATES");
    cout << "Enter the new price of each item (type 0 to keep the old price).\n\n";
    for (int i = 0; i < itemCount; i++) {
        cout << "  " << left << setw(10) << items[i].name << right
             << " per " << setw(6) << items[i].unit
             << " [now Rs " << items[i].price << "]";
        double newPrice = readDouble(" : Rs ", 0);
        if (newPrice > 0) {
            items[i].price = newPrice;
        }
    }
    saveRates();
}
void updateOneRate()
{
    printTitle("UPDATE ONE RATE");
    int index = findItem(readWord("Enter item name (e.g. Rice): "));
    if (index == -1)
    {
        cout << "   >> Item not found. Use 'View items and rates' to see the names.\n";
        return;
    }
    cout << "Current price of " << items[index].name << ": Rs "
         << items[index].price << " per " << items[index].unit << endl;
    items[index].price = readDouble("New price: Rs ", 1);
    saveRates();
}

void loadRates()
{
    ifstream file(RATES_FILE);

    if (!file)
    {
        cout << "\nWelcome! This looks like your first time using NutriPlan.\n";
        if (askYesNo("Do you want to enter today's grocery rates now?"))
        {
            updateAllRates();
        }
        else
        {
            cout << "   Using the built-in example rates.\n";
            saveRates();
        }
        return;
    }

    long long savedTime;
    file >> savedTime;

    string name;
    double price;
    while (file >> name >> price)
    {
        int index = findItem(name);
        if (index != -1)
        {
            items[index].price = price;
        }
    }
    file.close();

    long long now = time(0);
    long long daysOld = (now - savedTime) / (24 * 60 * 60);

    if (now - savedTime >= ONE_YEAR)
    {
        cout << "\n  *** Your rates are " << daysOld << " days old! ***\n";
        cout << "  A year has passed, so prices have likely changed.\n";
        cout << "  Please enter the new rates.\n";
        updateAllRates();
    }
    else
    {
        cout << "\n  Rates loaded (last updated " << daysOld << " day(s) ago).\n";
    }
}

void saveCustomItems()
{
    ofstream file(CUSTOM_FILE);
    if (!file)
    {
        cout << "   >> Error: could not save " << CUSTOM_FILE << endl;
        return;
    }
    for (int i = NUM_DEFAULT_ITEMS; i < itemCount; i++)
    {
        file << items[i].name << " " << items[i].category << " "
             << items[i].unit << " " << items[i].price << " "
             << items[i].weeklyNeed << " " << items[i].calories << " "
             << items[i].allergen << " " << items[i].isMeat << endl;
    }
    file.close();
}
void loadCustomItems()
{
    ifstream file(CUSTOM_FILE);
    if (!file)
        return;

    GroceryItem item;
    while (itemCount < MAX_ITEMS &&
           file >> item.name >> item.category >> item.unit >> item.price >> item.weeklyNeed >> item.calories >> item.allergen >> item.isMeat)
    {
        items[itemCount] = item;
        itemCount++;
    }
    file.close();

    int customCount = itemCount - NUM_DEFAULT_ITEMS;
    if (customCount > 0)
    {
        cout << "\n  Loaded " << customCount << " custom item(s).\n";
    }
}

void addCustomItem()
{
    printTitle("ADD A CUSTOM ITEM");

    if (itemCount >= MAX_ITEMS)
    {
        cout << "  Sorry, the item list is full (" << MAX_ITEMS << " items).\n";
        return;
    }

    GroceryItem item;

    item.name = readWord("  Item name (one word, use _ for spaces): ");
    if (findItem(item.name) != -1)
    {
        cout << "  >> That item already exists.\n";
        return;
    }

    cout << "\n  Categories:\n";
    for (int c = 0; c < NUM_CATEGORIES; c++)
    {
        cout << "    " << c + 1 << ". " << CATEGORIES[c] << endl;
    }
    int c = readInt("  Choose a category: ", 1, NUM_CATEGORIES);
    item.category = CATEGORIES[c - 1];

    item.unit = readWord("  Unit (e.g. kg, litre, pack, bottle): ");
    item.price = readDouble("  Price per " + item.unit + ": Rs ", 1);

    if (item.category == "Snacks")
    {
        item.weeklyNeed = readDouble("  Average healthy amount for ONE person per week: ", 0.01);
    }
    else
    {
        item.weeklyNeed = readDouble("  How much does ONE adult use per week? ", 0.01);
    }

    item.calories = readDouble("  Calories per " + item.unit + " (type 0 if you don't know): ", 0);

    cout << "\n  Does it contain an allergen?\n    0. None\n";
    for (int a = 0; a < NUM_ALLERGENS; a++)
    {
        cout << "    " << a + 1 << ". " << ALLERGENS[a] << endl;
    }
    int a = readInt("  Choose: ", 0, NUM_ALLERGENS);
    if (a == 0)
        item.allergen = "none";
    else
        item.allergen = ALLERGENS[a - 1];

    item.isMeat = false;
    if (item.category == "Protein")
    {
        item.isMeat = askYesNo("  Is it meat or fish?");
    }

    items[itemCount] = item;
    itemCount++;
    saveCustomItems();
    saveRates();
    cout << "  " << item.name << " was added to NutriPlan!\n";
}

void removeCustomItem()
{
    printTitle("REMOVE A CUSTOM ITEM");

    int customCount = itemCount - NUM_DEFAULT_ITEMS;
    if (customCount == 0)
    {
        cout << "  You have not added any custom items yet.\n";
        return;
    }

    for (int i = NUM_DEFAULT_ITEMS; i < itemCount; i++)
    {
        cout << "    " << i - NUM_DEFAULT_ITEMS + 1 << ". " << items[i].name
             << " (" << items[i].category << ")\n";
    }
    int choice = readInt("  Number to remove (0 = cancel): ", 0, customCount);
    if (choice == 0)
        return;

    int index = NUM_DEFAULT_ITEMS + choice - 1;
    string removedName = items[index].name;

    for (int i = index; i < itemCount - 1; i++)
    {
        items[i] = items[i + 1];
    }
    itemCount--;

    saveCustomItems();
    saveRates();
    cout << "  " << removedName << " was removed.\n";
}


