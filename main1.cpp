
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
void askPlanDetails(UserPlan &plan)
{
    printTitle("STEP 1 of 3 : YOUR BUDGET");

    plan.adults = readInt("  Number of adults (12 years and above): ", 0, 100);
    plan.children = readInt("  Number of children (under 12): ", 0, 100);
    while (plan.adults + plan.children == 0)
    {
        cout << "   >> There must be at least one person.\n";
        plan.adults = readInt("  Number of adults (12 years and above): ", 1, 100);
    }
    plan.people = plan.adults + plan.children;

    plan.adultEquivalent = plan.adults + plan.children * CHILD_FACTOR;

    cout << "\n  1. Weekly plan\n  2. Monthly plan\n";
    int choice = readInt("  Choose (1 or 2): ", 1, 2);

    if (choice == 1)
    {
        plan.days = 7;
        plan.planName = "Weekly";
    }
    else
    {
        plan.days = 30;
        plan.planName = "Monthly";
    }

    plan.budget = readDouble("  Your " + plan.planName + " grocery budget: Rs ", 1);
    plan.snackCost = 0;
}

void setStaples();

void askPreferences()
{
    printTitle("STEP 2 of 3 : PREFERENCES & ALLERGIES");

    for (int i = 0; i < itemCount; i++)
    {
        items[i].allowed = true;
        items[i].multiplier = 1;
        items[i].buyAmount = 0;
        items[i].buyCost = 0;
    }

    if (askYesNo("  Are you vegetarian?"))
    {
        for (int i = 0; i < itemCount; i++)
        {
            if (items[i].isMeat)
                items[i].allowed = false;
        }
        items[findItem("Lentils")].multiplier = 1.75;
        items[findItem("Chickpeas")].multiplier = 2.0;
        items[findItem("Eggs")].multiplier = 1.5;
    }

    cout << "\n  Allergies:\n";
    for (int a = 0; a < NUM_ALLERGENS; a++)
    {
        if (askYesNo("  - Allergic to " + ALLERGEN_INFO[a] + "?"))
        {
            for (int i = 0; i < itemCount; i++)
            {
                if (items[i].allergen == ALLERGENS[a])
                    items[i].allowed = false;
            }
        }
    }

    cout << endl;
    if (askYesNo("  Any foods you don't like?"))
    {
        cout << "\n  Items: ";
        for (int i = 0; i < itemCount; i++)
        {
            if (isSnack(i))
                continue;
            cout << items[i].name << " ";
        }
        cout << "\n  Type item names one at a time. Type 'done' to finish.\n";

        while (true)
        {
            string name = readWord("  Remove: ");
            if (toLowerCase(name) == "done")
                break;

            int index = findItem(name);
            if (index == -1)
            {
                cout << "     >> Not found, check the spelling.\n";
            }
            else
            {
                items[index].allowed = false;
                cout << "     " << items[index].name << " removed.\n";
            }
        }
    }

    setStaples();
}

void setStaples()
{
    int atta = findItem("Atta");
    int rice = findItem("Rice");

    cout << "\n  Roti and rice (these decide your atta and rice amounts):\n";

    items[atta].weeklyNeed = 0;
    if (items[atta].allowed)
    {
        int rotis = readInt("  - How many rotis does ONE adult eat per day? (usually 2-4): ", 0, 10);
        items[atta].weeklyNeed = rotis * ATTA_PER_ROTI * 7;
    }

    items[rice].weeklyNeed = 0;
    if (items[rice].allowed)
    {
        int plates = readInt("  - How many times a WEEK does ONE adult eat rice? (usually 2-5): ", 0, 21);
        items[rice].weeklyNeed = plates * RICE_PER_PLATE;
    }
}

double snackAverage(UserPlan plan, int i)
{
    return roundAmount(items[i].weeklyNeed * plan.people * plan.days / 7.0, items[i].unit);
}
void pickSnacks(UserPlan &plan) {
    printTitle("STEP 3 of 3 : SNACKS");

    if (!askYesNo("  Do you want to add snacks to your list?")) {
        return;
    }

    int snackIndex[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < itemCount; i++) {
        if (isSnack(i) && items[i].allowed) {
            snackIndex[count] = i;
            count++;
        }
    }
    if (count == 0) {
        cout << "  No snacks match your preferences and allergies.\n";
        return;
    }

    bool finished = false;
    while (!finished) {

        cout << "\n    No.  Snack        Price          Average for you\n";
        printLine('-', 62);
        for (int s = 0; s < count; s++) {
            int i = snackIndex[s];
            cout << "    " << left << setw(5) << s + 1 << setw(12) << items[i].name
                 << "Rs " << setw(7) << items[i].price << "/" << setw(7) << items[i].unit
                 << right << setw(6) << snackAverage(plan, i) << " " << items[i].unit
                 << endl;
        }
        cout << "\n  Pick a snack and how many. Type 0 when done.\n"
             << "  (Choosing a snack again changes its amount; amount 0 removes it.)\n\n";

        bool tooMuchOfASnack = false;

        while (true) {
            int choice = readInt("  Snack number (0 = done): ", 0, count);
            if (choice == 0) break;

            int i = snackIndex[choice - 1];
            double amount = readDouble("  How many " + items[i].unit + "(s) of "
                                       + items[i].name + "? ", 0);
            double newCost = amount * items[i].price;
            double otherSnacks = plan.snackCost - items[i].buyCost;

            if (otherSnacks + newCost > plan.budget) {
                cout << "   >> That is more than your whole budget! Try a smaller amount.\n";
                continue;
            }

            items[i].buyAmount = amount;
            items[i].buyCost = newCost;
            plan.snackCost = otherSnacks + newCost;

            double average = snackAverage(plan, i);
            if (amount > average) {
                cout << "   !! WARNING: " << amount << " " << items[i].unit
                     << " is more than the average of " << average
                     << " for your household.\n"
                     << "   !! Too much " << items[i].name << " is not good for your health.\n";
                tooMuchOfASnack = true;
            }
            cout << "   Snacks total so far: Rs " << plan.snackCost << endl;
        }

        double percent = plan.snackCost / plan.budget * 100;
        double leftForFood = plan.budget - plan.snackCost;

        cout << endl;
        printLine('-', 62);
        cout << "  Snacks cost        : Rs " << plan.snackCost << "  ("
             << setprecision(0) << percent << "% of your budget)\n" << setprecision(2);
        cout << "  Left for real food : Rs " << leftForFood << endl;
        printLine('-', 62);

        bool tooMuchMoney = percent > SNACK_LIMIT_PERCENT;
        if (tooMuchMoney) {
            printWarning("You are spending too much on snacks!");
            cout << "  Snacks should be less than " << setprecision(0) << SNACK_LIMIT_PERCENT
                 << "% of your budget (about Rs "
                 << plan.budget * SNACK_LIMIT_PERCENT / 100 << ").\n" << setprecision(2)
                 << "  The snack money is taken from your grocery budget, so you\n"
                 << "  may not have enough left for healthy food.\n";
        }

        if (tooMuchOfASnack || tooMuchMoney) {
            finished = !askYesNo("\n  Do you want to change your snacks?");
        } else {
            finished = true;
        }
    }
}
double fullNeed(UserPlan plan, int i) {
    return items[i].weeklyNeed * items[i].multiplier
           * plan.adultEquivalent * plan.days / 7.0;
}

void buyPortion(UserPlan &plan, int i, double fraction) {
    if (!items[i].allowed || isSnack(i)) return;

    double target      = roundAmount(fullNeed(plan, i) * fraction, items[i].unit);
    double extraAmount = target - items[i].buyAmount;
    double extraCost   = extraAmount * items[i].price;

    if (extraAmount > 0 && extraCost <= plan.moneyLeft) {
        items[i].buyAmount = target;
        items[i].buyCost   = items[i].buyCost + extraCost;
        plan.moneyLeft     = plan.moneyLeft - extraCost;
    }
}

void buildGroceryList(UserPlan &plan) {
    plan.moneyLeft = plan.budget - plan.snackCost;

    for (int i = 0; i < NUM_ESSENTIALS; i++)         buyPortion(plan, i, 0.5);
    for (int i = 0; i < NUM_ESSENTIALS; i++)         buyPortion(plan, i, 1.0);
    for (int i = NUM_ESSENTIALS; i < itemCount; i++) buyPortion(plan, i, 0.5);
    for (int i = NUM_ESSENTIALS; i < itemCount; i++) buyPortion(plan, i, 1.0);
}

int printGroceryList(UserPlan plan) {
    printTitle("YOUR " + plan.planName + " GROCERY LIST  -  "
               + to_string(plan.adults) + " adult(s), "
               + to_string(plan.children) + " child(ren)");

    int count = 0;
    double total = 0;

    for (int c = 0; c < NUM_CATEGORIES; c++) {
        bool headingPrinted = false;

        for (int i = 0; i < itemCount; i++) {
            if (items[i].category != CATEGORIES[c] || items[i].buyAmount == 0) continue;

            if (!headingPrinted) {
                cout << "\n  [" << CATEGORIES[c] << "]\n";
                headingPrinted = true;
            }
            cout << "    " << left << setw(14) << items[i].name
                 << right << setw(7) << items[i].buyAmount << " "
                 << left << setw(7) << items[i].unit << right
                 << "Rs " << setw(9) << items[i].buyCost << endl;
            total = total + items[i].buyCost;
            count++;
        }
    }

    cout << endl;
    printLine('-', 62);
    cout << "    Food        : Rs " << setw(10) << total - plan.snackCost << endl;
    cout << "    Snacks      : Rs " << setw(10) << plan.snackCost
         << "   (taken from the budget first)\n";
    cout << "    Total cost  : Rs " << setw(10) << total << endl;
    cout << "    Budget      : Rs " << setw(10) << plan.budget << endl;
    cout << "    Money left  : Rs " << setw(10) << plan.moneyLeft << endl;
    printLine('-', 62);

    double neededForFull = 0;
    int leftOut = 0;
    for (int i = 0; i < itemCount; i++)
    {
        if (!items[i].allowed || isSnack(i))
            continue;
        double fullAmount = roundAmount(fullNeed(plan, i), items[i].unit);
        neededForFull = neededForFull + fullAmount * items[i].price;
        if (items[i].buyAmount == 0)
            leftOut++;
    }

    if (leftOut > 0)
    {
        cout << "  Note: " << leftOut << " food item(s) didn't fit in your budget.\n";
    }
    if (neededForFull + plan.snackCost > plan.budget)
    {
        cout << "  For a COMPLETE list you would need about Rs " << setprecision(0)
             << ceil(neededForFull + plan.snackCost) << setprecision(2) << ".\n";
    }
    return count;
}

void printNutritionSummary(UserPlan plan)
{
    printTitle("NUTRITION SUMMARY");

    double totalCalories = 0;
    double snackCalories = 0;
    for (int i = 0; i < itemCount; i++)
    {
        double cal = items[i].buyAmount * items[i].calories;
        totalCalories = totalCalories + cal;
        if (isSnack(i))
            snackCalories = snackCalories + cal;
    }

    double perPersonPerDay = totalCalories / (plan.adultEquivalent * plan.days);

    cout << setprecision(0);
    cout << "  Calories per adult per day: about " << perPersonPerDay << " kcal\n";
    cout << "  (An average adult needs about 2000 - 2500 kcal per day;\n"
         << "   children need less, and the program already counts that.)\n\n";

    if (perPersonPerDay < 1500)
    {
        cout << "  WARNING: This is too little food. Try increasing the budget.\n";
    }
    else if (perPersonPerDay < 1800)
    {
        cout << "  This is a little low. Add more rotis, rice or lentils if you can.\n";
    }
    else if (perPersonPerDay <= 2800)
    {
        cout << "  Good! This is a healthy amount of food.\n";
    }
    else
    {
        cout << "  This is plenty of food - you may have leftovers.\n";
    }

    if (totalCalories > 0 && snackCalories > 0)
    {
        double snackPercent = snackCalories / totalCalories * 100;
        cout << "  " << snackPercent << "% of your calories come from snacks.";
        if (snackPercent > 15)
        {
            cout << " That is a lot - try fruit instead!";
        }
        cout << endl;
    }
    cout << setprecision(2);
}

void printBudgetChart()
{
    printTitle("WHERE YOUR MONEY GOES");

    double total = 0;
    for (int i = 0; i < itemCount; i++)
    {
        total = total + items[i].buyCost;
    }
    if (total == 0)
        return;

    cout << setprecision(0);
    for (int c = 0; c < NUM_CATEGORIES; c++)
    {
        double categoryCost = 0;
        for (int i = 0; i < itemCount; i++)
        {
            if (items[i].category == CATEGORIES[c])
            {
                categoryCost = categoryCost + items[i].buyCost;
            }
        }

        double percent = categoryCost / total * 100;
        int bars = percent / 2;

        cout << "  " << left << setw(11) << CATEGORIES[c] << right
             << setw(5) << percent << "%  ";
        for (int b = 0; b < bars; b++)
            cout << '#';
        cout << endl;
    }
    cout << setprecision(2);
}

void saveListToFile(UserPlan plan)
{
    ofstream file(LIST_FILE);
    if (!file)
    {
        cout << "   >> Error: could not create " << LIST_FILE << endl;
        return;
    }

    file << "NUTRIPLAN SHOPPING LIST (" << plan.planName << ", "
         << plan.adults << " adults, " << plan.children << " children)\n";
    file << "==================================================\n";
    file << fixed << setprecision(2);

    double total = 0;
    for (int c = 0; c < NUM_CATEGORIES; c++)
    {
        bool headingWritten = false;
        for (int i = 0; i < itemCount; i++)
        {
            if (items[i].category == CATEGORIES[c] && items[i].buyAmount > 0)
            {
                if (!headingWritten)
                {
                    file << "\n"
                         << CATEGORIES[c] << ":\n";
                    headingWritten = true;
                }
                file << "  [ ] " << left << setw(14) << items[i].name
                     << right << setw(7) << items[i].buyAmount << " "
                     << left << setw(7) << items[i].unit << right
                     << "Rs " << setw(9) << items[i].buyCost << "\n";
                total = total + items[i].buyCost;
            }
        }
    }
    file << "\n==================================================\n";
    file << "Estimated total: Rs " << total << endl;
    file.close();

    cout << "  Shopping list saved to \"" << LIST_FILE << "\".\n";
}
void showRecipeLinks()
{
    printTitle("RECIPE IDEAS");

    int listIndex[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < itemCount; i++)
    {
        if (items[i].buyAmount > 0 && !isSnack(i) && items[i].name != "Tea" && items[i].name != "Sugar" && items[i].name != "Oil")
        {
            listIndex[count] = i;
            count++;
            cout << "  " << setw(2) << count << ". " << items[i].name << endl;
        }
    }
    if (count == 0)
    {
        cout << "  No ingredients to choose from.\n";
        return;
    }

    cout << "\n  Choose up to 3 ingredients (type 0 when done).\n";
    string search = "";
    int picked = 0;
    while (picked < 3)
    {
        int choice = readInt("  Ingredient number: ", 0, count);
        if (choice == 0)
            break;
        search = search + "+" + toLowerCase(items[listIndex[choice - 1]].name);
        picked++;
    }
    if (picked == 0)
    {
        cout << "  No ingredients chosen.\n";
        return;
    }

    cout << "\n  Copy one of these links into your browser:\n\n";
    cout << "  Google    : https://www.google.com/search?q=easy+recipe" << search << endl;
    cout << "  YouTube   : https://www.youtube.com/results?search_query=recipe" << search << endl;
    cout << "  Allrecipes: https://www.allrecipes.com/search?q=" << search.substr(1) << endl;
}

void makeGroceryPlan()
{
    UserPlan plan;

    askPlanDetails(plan);
    askPreferences();
    pickSnacks(plan);
    buildGroceryList(plan);

    int itemCount = printGroceryList(plan);
    if (itemCount == 0)
    {
        cout << "\n  Your budget is too low to buy anything. Please try a larger budget.\n";
        return;
    }

    printNutritionSummary(plan);
    printBudgetChart();

    cout << endl;
    if (askYesNo("  Save this shopping list to a file?"))
    {
        saveListToFile(plan);
    }
    if (askYesNo("  Would you like recipe links? (optional)"))
    {
        showRecipeLinks();
    }
}

int main()
{
    cout << fixed << setprecision(2);

    printLine('*', 62);
    cout << "\n"
         << "        _   _       _        _ ____  _\n"
         << "       | \\ | |_   _| |_ _ __(_)  _ \\| | __ _ _ __\n"
         << "       |  \\| | | | | __| '__| | |_) | |/ _` | '_ \\\n"
         << "       | |\\  | |_| | |_| |  | |  __/| | (_| | | | |\n"
         << "       |_| \\_|\\__,_|\\__|_|  |_|_|   |_|\\__,_|_| |_|\n\n"
         << "          Eat well. Spend smart. Plan ahead.\n\n";
    printLine('*', 62);

    loadCustomItems();
    loadRates();

    int choice = 0;
    while (choice != 7)
    {
        printTitle("MAIN MENU");
        cout << "   1. Make a grocery plan\n"
             << "   2. View items and rates\n"
             << "   3. Update the rate of one item\n"
             << "   4. Update all rates\n"
             << "   5. Add a custom item\n"
             << "   6. Remove a custom item\n"
             << "   7. Exit\n";
        printLine('-', 62);
        choice = readInt("   Enter your choice (1-7): ", 1, 7);

        if (choice == 1)
            makeGroceryPlan();
        else if (choice == 2)
            showRates();
        else if (choice == 3)
            updateOneRate();
        else if (choice == 4)
            updateAllRates();
        else if (choice == 5)
            addCustomItem();
        else if (choice == 6)
            removeCustomItem();

        if (choice != 7)
            pressEnterToContinue();
    }

    cout << "\n  Thank you for using NutriPlan. Stay healthy!\n\n";
    return 0;
}