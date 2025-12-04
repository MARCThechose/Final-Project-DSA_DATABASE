#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct Container {
    string barcode;
    string origin;
    string contents;
    int arrivalMonth;
    int arrivalYear;
};

struct User {
    string username;
    string password;
};

enum ActionType { ADDED, REMOVED };

struct ActionRecord {
    ActionType type;
    Container data; 
};