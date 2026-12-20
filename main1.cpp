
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