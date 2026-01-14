# AFL Percentage Calculator
## Purpose
The purpose of this program is to determine how many points your team needs to win by in order to overtake the team you are playing on percentage in a game of AFL (Australian Football League) football.

This is often difficult to work out by hand, especially if you are playing the team you wish to overtake as the margin required changes depending on how many points have been scored, and I know I've found myself in situations where I just want to have a simple objective answer, thus this program was made.
## How to run
This repository contains the source code for the program, written in C++, and can be compiled using the following command on your choice of CLI (powershell, Ubuntu CLI etc):

```
g++ AFLPercentageCalculator.cpp -o AFLPercentageCalculator
```

Then can be executed with the following command:

```
./AFLPercentageCalculator
```

You will then be met with the following prompts to enter the required information before the calculation can begin:

```
Total Points For (team with lower percentage): 
Total Points Against (team with lower percentage): 
Total Points For (team with higher percentage): 
Total Points Against (team with higher percentage): 
Highest score by one team to search up to (enter 250 if unsure):
```

Voila, you should now have an output detailing the minimum margin(s) needed to overtake the other team on percentage, up to the score you gave in the 5th parameter:

```
Thank you. Calculations will now begin..

Calculations complete. Here's what we've got:

Firstly, you won't be able to overtake on percentage unless you score at least 96 point(s).
You'll have to win by at least 96 point(s) to overtake on percentage if you score between 96 and 167 points inclusive.
You'll have to win by at least 97 point(s) to overtake on percentage if you score between 168 and 250 points inclusive.
```
