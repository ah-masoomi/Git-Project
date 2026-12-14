#pragma once
#include <string>

class VcsException {
protected:
    std::string message;
public:
    explicit VcsException(const std::string& msg);
    virtual ~VcsException();
    virtual std::string getMessage() const;
    virtual std::string getName() const;
};