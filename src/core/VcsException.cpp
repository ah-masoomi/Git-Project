#include "core/VcsException.hpp"

VcsException::VcsException(const std::string& msg) : message(msg) {}

VcsException::~VcsException() {}

std::string VcsException::getMessage() const {
    return message;
}

std::string VcsException::getName() const {
    return "VcsException";
}