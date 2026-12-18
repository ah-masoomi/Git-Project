#include "core/Commit.hpp"

Commit::Commit()
    : hash(""), parentHash(""), authorName(""), authorEmail(""), timestamp(0), message("") {}

Commit::Commit(const std::string& h, const std::string& parent, const std::string& name,
               const std::string& email, std::int64_t ts, const std::string& msg)
    : hash(h), parentHash(parent), authorName(name), authorEmail(email),
      timestamp(ts), message(msg) {}

bool Commit::operator<(const Commit& other) const {
    return hash < other.hash;
}

bool Commit::operator==(const Commit& other) const {
    return hash == other.hash;
}