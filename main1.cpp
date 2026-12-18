#include <iostream>   // cin, cout
#include <fstream>    // ifstream, ofstream (files)
#include <string>     // string
#include <iomanip>    // setw, setprecision, fixed (neat tables)
#include <cmath>      // ceil (rounding up)
#include <ctime>      // time (checking if one year has passed)

using namespace std;

// =================================================================
//                          DATA TYPES
// =================================================================

// Information about ONE grocery item
struct GroceryItem {
    string name;          // e.g. "Rice"
    string category;      // e.g. "Grains"
    string unit;          // e.g. "kg"
    double price;         // price of ONE unit in Rupees
    double weeklyNeed;    // amount ONE person needs in ONE week
                          // (for snacks: the AVERAGE healthy amount)
    double calories;      // calories in ONE unit
    string allergen;      // "none", "gluten", "dairy", "eggs", "nuts", "fish"
    bool   isMeat;        // true for chicken, beef, fish

    // These are filled in when a list is made
    bool   allowed;       // false if removed by preferences
    double buyAmount;     // how much we will buy
    double buyCost;       // how much it will cost
};