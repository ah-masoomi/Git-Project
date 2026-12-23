#include "core/Config.hpp"

using namespace std;

Config::Config() : userName(""), userEmail(""), remotePath("") {}

bool Config::isRegistered() const {
    return !userName.empty() && !userEmail.empty();
}

bool Config::hasRemote() const {
    return !remotePath.empty();
}