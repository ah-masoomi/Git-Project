#include "algorithms/Hasher.hpp"
#include <cstdint>
#include <cstring>
#include <sstream>
#include <iomanip>
#include <iostream>

using namespace std;

namespace {

uint32_t rotl(uint32_t x, uint32_t n) {
    return (x << n) | (x >> (32 - n));
}

string toHex(const uint8_t* digest) {
    ostringstream oss;
    for (int i = 0; i < 20; ++i) {
        oss << hex << setw(2) << setfill('0') << static_cast<int>(digest[i]);
    }
    return oss.str();
}

void sha1Raw(const string& data, uint8_t out[20]) {
    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xEFCDAB89;
    uint32_t h2 = 0x98BADCFE;
    uint32_t h3 = 0x10325476;
    uint32_t h4 = 0xC3D2E1F0;

    string msg = data;
    uint64_t bitLen = static_cast<uint64_t>(msg.size()) * 8;
    msg.push_back(static_cast<char>(0x80));
    while ((msg.size() % 64) != 56) msg.push_back(static_cast<char>(0));
    for (int i = 7; i >= 0; --i) {
        msg.push_back(static_cast<char>((bitLen >> (i * 8)) & 0xFF));
    }

    for (size_t chunk = 0; chunk < msg.size(); chunk += 64) {
        uint32_t w[80];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4])) << 24) |
                   (static_cast<uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4 + 1])) << 16) |
                   (static_cast<uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4 + 2])) << 8) |
                   (static_cast<uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4 + 3])));
        }
        for (int i = 16; i < 80; ++i) {
            w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        }

        uint32_t a = h0, b = h1, c = h2, d = h3, e = h4;
        for (int i = 0; i < 80; ++i) {
            uint32_t f, k;
            if (i < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999;
            } else if (i < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            } else if (i < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }
            uint32_t temp = rotl(a, 5) + f + e + k + w[i];
            e = d;
            d = c;
            c = rotl(b, 30);
            b = a;
            a = temp;
        }
        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
    }

    out[0] = static_cast<uint8_t>((h0 >> 24) & 0xFF);
    out[1] = static_cast<uint8_t>((h0 >> 16) & 0xFF);
    out[2] = static_cast<uint8_t>((h0 >> 8) & 0xFF);
    out[3] = static_cast<uint8_t>(h0 & 0xFF);
    out[4] = static_cast<uint8_t>((h1 >> 24) & 0xFF);
    out[5] = static_cast<uint8_t>((h1 >> 16) & 0xFF);
    out[6] = static_cast<uint8_t>((h1 >> 8) & 0xFF);
    out[7] = static_cast<uint8_t>(h1 & 0xFF);
    out[8] = static_cast<uint8_t>((h2 >> 24) & 0xFF);
    out[9] = static_cast<uint8_t>((h2 >> 16) & 0xFF);
    out[10] = static_cast<uint8_t>((h2 >> 8) & 0xFF);
    out[11] = static_cast<uint8_t>(h2 & 0xFF);
    out[12] = static_cast<uint8_t>((h3 >> 24) & 0xFF);
    out[13] = static_cast<uint8_t>((h3 >> 16) & 0xFF);
    out[14] = static_cast<uint8_t>((h3 >> 8) & 0xFF);
    out[15] = static_cast<uint8_t>(h3 & 0xFF);
    out[16] = static_cast<uint8_t>((h4 >> 24) & 0xFF);
    out[17] = static_cast<uint8_t>((h4 >> 16) & 0xFF);
    out[18] = static_cast<uint8_t>((h4 >> 8) & 0xFF);
    out[19] = static_cast<uint8_t>(h4 & 0xFF);
}

}

string Hasher::sha1(const string& data) {
    uint8_t digest[20];
    sha1Raw(data, digest);
    return toHex(digest);
}

string Hasher::hashBlob(const string& content) {
    string header = "blob " + to_string(content.size()) + "\0";
    return sha1(header + content);
}

string Hasher::hashCommit(const string& parentHash,
                          const MyArrayList<pair<string, string>>& filePairs,
                          const string& author,
                          int64_t timestamp,
                          const string& message) {
    ostringstream oss;
    oss << parentHash << "\n";
    for (size_t i = 0; i < filePairs.size(); ++i) {
        oss << filePairs.get(i).first << ":" << filePairs.get(i).second << "\n";
    }
    oss << author << "\n" << timestamp << "\n" << message;
    string raw = oss.str();
    string header = "commit " + to_string(raw.size()) + "\0";
    return sha1(header + raw);
}