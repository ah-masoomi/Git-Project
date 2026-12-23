#pragma once
#include <string>
#include <iostream>

using namespace std;

class Config {
public:
    string userName;
    string userEmail;
    string remotePath;

    Config();
    bool isRegistered() const;
    bool hasRemote() const;
};