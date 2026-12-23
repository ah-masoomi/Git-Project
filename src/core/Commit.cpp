#include "core/Commit.hpp"

using namespace std;

Commit::Commit()
    : hash(""), parentHash(""), authorName(""), authorEmail(""), timestamp(0), message("") {}

Commit::Commit(const string& h, const string& parent, const string& name,
               const string& email, int64_t ts, const string& msg)
    : hash(h), parentHash(parent), authorName(name), authorEmail(email),
      timestamp(ts), message(msg) {}

bool Commit::operator<(const Commit& other) const {
    return hash < other.hash;
}

bool Commit::operator==(const Commit& other) const {
    return hash == other.hash;
}