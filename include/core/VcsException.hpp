#pragma once
#include <string>
#include <iostream>

using namespace std;

class VcsException {
protected:
    string message;
public:
    explicit VcsException(const string& msg);
    virtual ~VcsException();
    virtual string getMessage() const;
    virtual string getName() const;
};