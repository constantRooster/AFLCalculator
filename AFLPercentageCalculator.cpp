#include "AFLPercentageCalculator.h"
#include <iostream>
#include <stdio.h>
#include <math.h>
#include <vector>

using namespace std;

/*Function to perform the main complex calculation requireds*/
double Calculate(int p[4], int x) {

    return ((-(p[1]+p[2])+sqrt((pow(p[1]+p[2],2)+4*(pow(x,2)+x*(p[0]+p[3])+(p[0]*p[3])-(p[1]*p[2])))))/2);

}

/*Find starting x coordinate (low percentage team score) that doesn't result in a negative score
being required for the opposition, so we can skip those values to speed it up*/
int FindLowerBound(int p[4]) {

    double calculatedScore = -1;
    int tempX = 0;

    while (calculatedScore < 0) {

        calculatedScore = Calculate(p, tempX);

        if (calculatedScore < 0) {tempX++;}

    }

    return tempX;

}

/*Finds the highest margin the team can win by that doesn't, for any scores between
the lower and upper bounds, allow them to overtake the other team.
This is an important baseline value to provide CalculateMinimumMargin() with its starting value*/
int FindStartingMargin(int p[4], int Lbound, int Ubound) {

    double calculatedScore;
    double margin;
    double tempMargin;
    bool reachedEnd = false;

    if (Lbound >= Ubound) {return -1;}

    calculatedScore = Calculate(p, Lbound);

    margin = Lbound-calculatedScore;

    margin = floor(margin);

    while (!reachedEnd) {
        
        for (int i = Lbound; i <= Ubound; i++) {

            calculatedScore = Calculate(p, i);

            tempMargin = i-calculatedScore;

            if (tempMargin < margin) {

                margin--;

                break;

            }

            if (i >= Ubound) {

                reachedEnd = true;

            }

        }

    }

    return margin;

}

/*Function that takes in all previously calculated information and calculates the minimum
margin required to overtake between the given bounds. It will determine all minimum margins
required if more than one is needed to span the given bounds, and returns information as
a 2-dimensional vector*/
vector<vector<int>> CalculateMinimumMargin(int p[4], int sMargin, int LBound, int UBound) {

    vector<vector<int>> results;
    double calculatedScore;
    bool in = false;
    int inBound = 0;
    int outBound = 0;

    sMargin++;

    while (!(inBound == LBound && outBound == UBound)) {

        for (int i = LBound; i <= UBound; i++) {

            calculatedScore = Calculate(p, i);

            if (i-calculatedScore < sMargin && !in) {

                in = true;
                inBound = i;

            }

            if ((i-calculatedScore >= sMargin && in)) {

                in = false;
                outBound = i-1;

            }

            if (i == UBound && in) {

                in = false;
                outBound = UBound;

            }

        }

        results.push_back({inBound, outBound, sMargin});

        if (inBound == LBound && outBound < UBound) {

            LBound = outBound+1;

        } else if (inBound > LBound && outBound == UBound) {

            UBound = inBound-1;

        }

        in = false;

        sMargin++;

    }

   
    return results;
    

}

/*Communicates the results to the user*/
void CommunicateMinimumMargin(vector<vector<int>> results, int UBound) {

    bool done = false;
    int minScore;
    int minMargin;
    int leng = results.size();
    int index = 0;
    int marginStore;

    cout << "Calculations complete. Here's what we've got:\n\n";
    
    minScore = results[0][0];
    for (int i = 1; i < leng; i++) {

        if (results[i][0] < minScore) {minScore=results[i][0];}

    }

    cout << "Firstly, you won't be able to overtake on percentage unless you score at least " << minScore << " point(s).\n";

    minMargin = results[0][2];
    marginStore = -1;

    for (int i = 0; i < leng; i++) {

        for (int j = 0; j < leng; j++) {

            if (results[j][2] < minMargin && results[j][2] > marginStore) {index=j;minMargin=results[j][2];}

        }

        cout << "You'll have to win by at least " << results[index][2] << " point(s) to overtake on percentage if you score between " << results[index][0] << " and " << results[index][1] << " points inclusive.\n";

        marginStore = results[index][2];
        minMargin = UBound+1;
        index = -1;
        
    }

}

/*Main function that coordinates all others*/
vector<vector<int>> Orchestrator(vector<int> inp) {

    int points[4];
    int lowerBound;
    int upperBound;
    int startingMargin;
    vector<vector<int>> results;
    vector<int> inputs(5);

    inputs = inp;

    points[0] = inputs[0];
    points[1] = inputs[1];
    points[2] = inputs[2];
    points[3] = inputs[3];
    upperBound = inputs[4];

    lowerBound = FindLowerBound(points);

    startingMargin = FindStartingMargin(points, lowerBound, upperBound);

    if (startingMargin >= 0) {

        results = CalculateMinimumMargin(points, startingMargin, lowerBound, upperBound);

        CommunicateMinimumMargin(results, upperBound);

    } else {

        cout << "Hmm, something didn't quite work with the calculations.\n\n";
        cout << "Try choosing a larger upper bound (the last number) or reassess the other numbers for typos.\n";

    }

    return results;
}