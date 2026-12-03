/*
 * Smart Travel Planner
 * Course : Programming Fundamentals
  Aatiqa Khan    Roll No: F26BSCS015
  Isma Ignatia   Roll No: F26BSCS44
 *
 * HEADERS
 */

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// constants 
const int NUM_DESTINATIONS = 4;
const int NUM_ACTIVITIES = 5;
const int MIN_TRAVELLERS = 1;
const int MAX_TRAVELLERS = 10;
const int MIN_DAYS = 1;
const int MAX_DAYS = 30;
const int MIN_BUDGET = 1;
const int MAX_BUDGET = 2000000000;     // no  upper limit for the budget
const int TRAVELLERS_PER_ROOM = 2;
const int MENU_PLAN = 1;
const int MENU_VIEW = 2;
const int MENU_EXIT = 3;

//  Function prototypes 
void displayMenu();
bool handleMenuChoice();
void planTrip();
void exitProgram();
void getTripDetails(int& destination, int& travellers, int& days);
int selectDestination();
void getTravellersAndDuration(int& travellers, int& days);
int getBudget();
bool validateInput(int value, int minimum, int maximum);
void selectActivities(bool& act1, bool& act2, bool& act3, bool& act4, bool& act5);
void calculateTripCost(int destination, int travellers, int days,
    bool act1, bool act2, bool act3, bool act4, bool act5,
    int& accCost, int& transCost, int& foodCost, int& actCost, int& totalCost);
int calculateAccommodationCost(int destination, int travellers, int days);
int calculateTransportationCost(int destination, int travellers);
int calculateFoodCost(int destination, int travellers, int days);
int calculateActivityCost(bool act1, bool act2, bool act3, bool act4, bool act5, int travellers);
int calculateTotalCost(int accCost, int transCost, int foodCost, int actCost);
bool compareTotalCostWithBudget(int totalCost, int budget, int& difference);
void displayTripSummary(int destination, int travellers, int days,
    bool act1, bool act2, bool act3, bool act4, bool act5,
    int accCost, int transCost, int foodCost, int actCost, int totalCost,
    int budget, bool withinBudget, int difference);
// Added functions (data lookup and destination list)
void displayDestinations();
string getDestinationName(int destination);
int getAccommodationRate(int destination);
int getTransportRate(int destination);
int getFoodRate(int destination);
string getActivityName(int activity);
int getActivityPrice(int activity);

/ --main: only the menu loop and function calls--
int main()
{
    bool running = true;
    while (running)
    {
        displayMenu();
        running = handleMenuChoice();
    }
    return 0;
}

// Shows the main menu.
void displayMenu()
{
    cout << "\n===== SMART TRAVEL PLANNER =====\n";
    cout << "1. Plan a trip\n";
    cout << "2. View available destinations\n";
    cout << "3. Exit\n";
}

// Reads the menu choice and runs the chosen option.
// Returns false when the user chooses Exit, otherwise true.
bool handleMenuChoice()
{
    int choice;
    bool running = true;

    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == MENU_PLAN)
    {
        planTrip();
    }
    else if (choice == MENU_VIEW)
    {
        displayDestinations();
    }
    else if (choice == MENU_EXIT)
    {
        exitProgram();
        running = false;
    }
    else
    {
        cout << "Invalid choice. Please enter 1, 2 or 3.\n";
    }
    return running;
}

// Runs one complete trip plan in the required order.
void planTrip()
{
    int destination, travellers, days, budget;
    bool act1, act2, act3, act4, act5;
    int accCost, transCost, foodCost, actCost, totalCost, difference;
    bool withinBudget;

    getTripDetails(destination, travellers, days);
    selectActivities(act1, act2, act3, act4, act5);
    budget = getBudget();
    calculateTripCost(destination, travellers, days, act1, act2, act3, act4, act5,
        accCost, transCost, foodCost, actCost, totalCost);
    withinBudget = compareTotalCostWithBudget(totalCost, budget, difference);
    displayTripSummary(destination, travellers, days, act1, act2, act3, act4, act5,
        accCost, transCost, foodCost, actCost, totalCost,
        budget, withinBudget, difference);
}

// Displays a goodbye message.
void exitProgram()
{
    cout << "Thank you for using Smart Travel Planner. Goodbye!\n";
}

// Collects the destination, number of travellers and duration.
void getTripDetails(int& destination, int& travellers, int& days)
{
    destination = selectDestination();
    getTravellersAndDuration(travellers, days);
}

// Shows the destinations and reads a valid destination number (1 to 4).
int selectDestination()
{
    int destination;
    bool valid = false;

    displayDestinations();
    while (!valid)
    {
        cout << "Enter destination number (1-" << NUM_DESTINATIONS << "): ";
        cin >> destination;
        valid = validateInput(destination, 1, NUM_DESTINATIONS);
        if (!valid)
        {
            cout << "Invalid destination. Please enter a number from 1 to "
                << NUM_DESTINATIONS << ".\n";
        }
    }
    return destination;
}

// Reads a valid number of travellers and a valid duration (each is re-asked until valid).
void getTravellersAndDuration(int& travellers, int& days)
{
    bool valid = false;

    while (!valid)
    {
        cout << "Enter number of travellers (" << MIN_TRAVELLERS << "-" << MAX_TRAVELLERS << "): ";
        cin >> travellers;
        valid = validateInput(travellers, MIN_TRAVELLERS, MAX_TRAVELLERS);
        if (!valid)
        {
            cout << "Invalid number of travellers. Please enter " << MIN_TRAVELLERS
                << " to " << MAX_TRAVELLERS << ".\n";
        }
    }

    valid = false;
    while (!valid)
    {
        cout << "Enter trip duration in days (" << MIN_DAYS << "-" << MAX_DAYS << "): ";
        cin >> days;
        valid = validateInput(days, MIN_DAYS, MAX_DAYS);
        if (!valid)
        {
            cout << "Invalid duration. Please enter " << MIN_DAYS
                << " to " << MAX_DAYS << " days.\n";
        }
    }
}

// Reads a valid budget (a whole number greater than 0).
int getBudget()
{
    int budget;
    bool valid = false;

    while (!valid)
    {
        cout << "Enter your budget in PKR: ";
        cin >> budget;
        valid = validateInput(budget, MIN_BUDGET, MAX_BUDGET);
        if (!valid)
        {
            cout << "Invalid budget. Please enter a whole number greater than 0.\n";
        }
    }
    return budget;
}

// Checks that value lies between minimum and maximum (both included).
bool validateInput(int value, int minimum, int maximum)
{
    bool valid;

    if (value >= minimum)
    {
        if (value <= maximum)
        {
            valid = true;
        }
        else
        {
            valid = false;
        }
    }
    else
    {
        valid = false;
    }
    return valid;
}

// Lets the user add activities one at a time (1 to 5 adds, 0 finishes).
// The five bool variables replace the array in the Component 1 design.
void selectActivities(bool& act1, bool& act2, bool& act3, bool& act4, bool& act5)
{
    int choice;
    bool valid, finished = false, showList = true, alreadyAdded;

    act1 = false;
    act2 = false;
    act3 = false;
    act4 = false;
    act5 = false;

    while (!finished)
    {
        if (showList)
        {
            cout << "\nAvailable activities (PKR per person)\n";
            for (int i = 1; i <= NUM_ACTIVITIES; i++)
            {
                cout << i << ". " << left << setw(12) << getActivityName(i)
                    << getActivityPrice(i) << "\n";
            }
            showList = false;
        }

        cout << "Enter activity number to add (1-" << NUM_ACTIVITIES << "), or 0 to finish: ";
        cin >> choice;
        valid = validateInput(choice, 0, NUM_ACTIVITIES);

        if (!valid)
        {
            cout << "Invalid activity choice. Enter 1 to " << NUM_ACTIVITIES
                << " to add an activity or 0 to finish.\n";
            showList = true;
        }
        else if (choice == 0)
        {
            finished = true;
        }
        else
        {
            alreadyAdded = false;
            if (choice == 1)
            {
                if (act1) alreadyAdded = true; else act1 = true;
            }
            else if (choice == 2)
            {
                if (act2) alreadyAdded = true; else act2 = true;
            }
            else if (choice == 3)
            {
                if (act3) alreadyAdded = true; else act3 = true;
            }
            else if (choice == 4)
            {
                if (act4) alreadyAdded = true; else act4 = true;
            }
            else
            {
                if (act5) alreadyAdded = true; else act5 = true;
            }

            if (alreadyAdded)
            {
                cout << "Activity already added. It is counted once.\n";
            }
            else
            {
                cout << "Added: " << getActivityName(choice) << "\n";
            }
        }
    }
}

// Calculates every cost of the trip by calling the five cost functions.
void calculateTripCost(int destination, int travellers, int days,
    bool act1, bool act2, bool act3, bool act4, bool act5,
    int& accCost, int& transCost, int& foodCost, int& actCost, int& totalCost)
{
    accCost = calculateAccommodationCost(destination, travellers, days);
    transCost = calculateTransportationCost(destination, travellers);
    foodCost = calculateFoodCost(destination, travellers, days);
    actCost = calculateActivityCost(act1, act2, act3, act4, act5, travellers);
    totalCost = calculateTotalCost(accCost, transCost, foodCost, actCost);
}

// Accommodation = rooms x nights x rate, rooms = travellers / 2 rounded up, nights = days - 1.
int calculateAccommodationCost(int destination, int travellers, int days)
{
    int rooms = (travellers + TRAVELLERS_PER_ROOM - 1) / TRAVELLERS_PER_ROOM;
    int nights = days - 1;
    int rate = getAccommodationRate(destination);
    int cost = rooms * nights * rate;
    return cost;
}

// Transport = travellers x transport rate.
int calculateTransportationCost(int destination, int travellers)
{
    int rate = getTransportRate(destination);
    int cost = travellers * rate;
    return cost;
}

// Food = travellers x days x food rate.
int calculateFoodCost(int destination, int travellers, int days)
{
    int rate = getFoodRate(destination);
    int cost = travellers * days * rate;
    return cost;
}

// Activities = travellers x (sum of the prices of the selected activities).
int calculateActivityCost(bool act1, bool act2, bool act3, bool act4, bool act5, int travellers)
{
    int cost = 0;

    if (act1) cost = cost + getActivityPrice(1);
    if (act2) cost = cost + getActivityPrice(2);
    if (act3) cost = cost + getActivityPrice(3);
    if (act4) cost = cost + getActivityPrice(4);
    if (act5) cost = cost + getActivityPrice(5);

    cost = cost * travellers;
    return cost;
}

// Total = accommodation + transport + food + activities.
int calculateTotalCost(int accCost, int transCost, int foodCost, int actCost)
{
    int total = accCost + transCost + foodCost + actCost;
    return total;
}

// Returns true if totalCost <= budget (equal counts as within budget).
// difference is the amount remaining or the amount exceeded.
bool compareTotalCostWithBudget(int totalCost, int budget, int& difference)
{
    bool withinBudget;

    if (totalCost <= budget)
    {
        withinBudget = true;
        difference = budget - totalCost;
    }
    else
    {
        withinBudget = false;
        difference = totalCost - budget;
    }
    return withinBudget;
}

// Displays the trip summary in the required order.
void displayTripSummary(int destination, int travellers, int days,
    bool act1, bool act2, bool act3, bool act4, bool act5,
    int accCost, int transCost, int foodCost, int actCost, int totalCost,
    int budget, bool withinBudget, int difference)
{
    bool anySelected = false;

    cout << "\n========== TRIP SUMMARY ==========\n";
    cout << "Destination: " << getDestinationName(destination) << "\n";
    cout << "Travellers: " << travellers << "\n";
    cout << "Duration: " << days << " day(s)\n";

    cout << "Activities: ";
    if (act1) { cout << getActivityName(1); anySelected = true; }
    if (act2) { if (anySelected) cout << ", "; cout << getActivityName(2); anySelected = true; }
    if (act3) { if (anySelected) cout << ", "; cout << getActivityName(3); anySelected = true; }
    if (act4) { if (anySelected) cout << ", "; cout << getActivityName(4); anySelected = true; }
    if (act5) { if (anySelected) cout << ", "; cout << getActivityName(5); anySelected = true; }
    if (!anySelected) cout << "None";
    cout << "\n";

    cout << "\nCost breakdown (PKR)\n";
    cout << "Accommodation: " << accCost << "\n";
    cout << "Transport: " << transCost << "\n";
    cout << "Food: " << foodCost << "\n";
    cout << "Activities: " << actCost << "\n";
    cout << "Total estimated cost: " << totalCost << "\n";

    cout << "\nBudget: " << budget << "\n";
    if (withinBudget)
    {
        cout << "WITHIN BUDGET - remaining PKR " << difference << "\n";
    }
    else
    {
        cout << "OVER BUDGET - exceeded by PKR " << difference << "\n";
    }
}

// Shows all destinations with their rates (menu option 2 and trip planning).
void displayDestinations()
{
    cout << "\nAvailable destinations (PKR)\n";
    cout << left << setw(5) << "No." << setw(10) << "Name"
        << setw(16) << "Room/night" << setw(16) << "Transport" << "Food/day\n";
    for (int i = 1; i <= NUM_DESTINATIONS; i++)
    {
        cout << left << setw(5) << i << setw(10) << getDestinationName(i)
            << setw(16) << getAccommodationRate(i) << setw(16) << getTransportRate(i)
            << getFoodRate(i) << "\n";
    }
}

/ --Data lookup functions(replace arrays)
string getDestinationName(int destination)
{
    string name;
    switch (destination)
    {
    case 1: name = "Murree"; break;
    case 2: name = "Hunza"; break;
    case 3: name = "Swat"; break;
    default: name = "Naran"; break;
    }
    return name;
}

int getAccommodationRate(int destination)       // PKR per room per night
{
    int rate;
    switch (destination)
    {
    case 1: rate = 9000; break;
    case 2: rate = 12000; break;
    case 3: rate = 8000; break;
    default: rate = 10000; break;
    }
    return rate;
}

int getTransportRate(int destination)           // PKR per person, return trip
{
    int rate;
    switch (destination)
    {
    case 1: rate = 4000; break;
    case 2: rate = 15000; break;
    case 3: rate = 6000; break;
    default: rate = 8000; break;
    }
    return rate;
}

int getFoodRate(int destination)                // PKR per person per day
{
    int rate;
    switch (destination)
    {
    case 1: rate = 3000; break;
    case 2: rate = 3000; break;
    case 3: rate = 2000; break;
    default: rate = 2500; break;
    }
    return rate;
}

string getActivityName(int activity)
{
    string name;
    switch (activity)
    {
    case 1: name = "Sightseeing"; break;
    case 2: name = "Hiking"; break;
    case 3: name = "Boating"; break;
    case 4: name = "Museum"; break;
    default: name = "Adventure"; break;
    }
    return name;
}

int getActivityPrice(int activity)              // PKR per person, same for every destination
{
    int price;
    switch (activity)
    {
    case 1: price = 600; break;
    case 2: price = 1200; break;
    case 3: price = 1100; break;
    case 4: price = 350; break;
    default: price = 1800; break;
    }
    return price;
}
