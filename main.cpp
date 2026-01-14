#include "AFLPercentageCalculator.h"
#include <iostream>
#include <stdio.h>
#include <math.h>
#include <vector>

using namespace std;

/*Gets the inputs needed for calculation from the user*/
int main() {

    vector<int> inp(5);

    cout << "Hello, type the following numbers pressing enter after each one entered:\n";
    cout << "Total Points For (team with lower percentage): ";
    cin >> inp[0];
    cout << "Total Points Against (team with lower percentage): ";
    cin >> inp[1];
    cout << "Total Points For (team with higher percentage): ";
    cin >> inp[2];
    cout << "Total Points Against (team with higher percentage): ";
    cin >> inp[3];
    cout << "Highest score by one team to search up to (enter 250 if unsure): ";
    cin >> inp[4];
    cout << "\nThank you. Calculations will now begin..\n\n";

    Orchestrator(inp);
    return 0;

}