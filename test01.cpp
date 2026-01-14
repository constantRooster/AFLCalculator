#include "AFLPercentageCalculator.h"
#include <stdio.h>
#include <iostream>
#include <math.h>
#include <vector>

int main () {

    vector<vector<int>> results;

    vector<int> input = {1, 1, 1, 1, 250};
    vector<vector<int>> expectedResults = {{0, 250, 1}};

    results = Orchestrator(input);

    if (results != expectedResults) {

        std::cout << "Sanity test FAILED! Output is: " << endl;

        int ab = results.size();

        for (int i = 0; i < ab; i++) {

            for (int j = 0; j < results[i].size(); j++) {

                std::cout << results[i][j] << " ";

            }

        }

        std::cout << endl << "Should be: " << endl;

        for (int i = 0; i < expectedResults[0].size(); i++) {

            std::cout << expectedResults[0][i] << " ";

        }
        std::cout << endl;

        return 1;

    } else {

        std::cout << "Sanity test PASSED!" << endl;

    }

    return 0;

}