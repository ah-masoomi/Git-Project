#include "core/VcsException.hpp"

using namespace std;

VcsException::VcsException(const string& msg) : message(msg) {}

VcsException::~VcsException() {}

string VcsException::getMessage() const {
    return message;
}

string VcsException::getName() const {
    return "VcsException";
}