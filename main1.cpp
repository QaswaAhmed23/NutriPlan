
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
