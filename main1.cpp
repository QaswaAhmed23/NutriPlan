#include <iostream>   
#include <fstream>    
#include <string>     
#include <iomanip>    // setw, setprecision, fixed (neat tables)
#include <cmath>      
#include <ctime>     

using namespace std;
// Information about ONE grocery item
struct GroceryItem {
    string name;          
    string category;      
    string unit;           
    double price;         // price of ONE unit in Rupees
    double weeklyNeed;    // amount ONE person needs in ONE week
    
    double calories;      // calories in ONE unit
    string allergen;      
    bool   isMeat;        // true for chicken, beef, fish

    // These are filled in when a list is made
    bool   allowed;       
    double buyAmount;     
    double buyCost;       
};