#pragma once
#include <string>

class Config {
public:
    std::string userName;
    std::string userEmail;
    std::string remotePath;

    Config();
    bool isRegistered() const;
    bool hasRemote() const;
};