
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