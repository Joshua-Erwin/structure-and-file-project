/* 
Author: Joshua Erwin 
Date: 11/16/2021
Instructor: Dr. Shrestha
Description: The header file for the rest of my code
*/

#include <iostream>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

// Global veriables 
const int TESTSGIVEN = 5;
enum Operation {Add=1, Remove=2, Display=3, Search=4, Results=5, Quit=6};
struct Student{
string name;
int id;
int numTest;
int* testScores;
float averageTest;
};

// Declaring functions
void add_Student();
void remove_Student(int idRemove);
void display();
void search(int idFind);
int getNumber();
void exportResults();
