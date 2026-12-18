#include "algorithms/Hasher.hpp"
#include <cstdint>
#include <cstring>
#include <sstream>
#include <iomanip>

namespace {

std::uint32_t rotl(std::uint32_t x, std::uint32_t n) {
    return (x << n) | (x >> (32 - n));
}

std::string toHex(const std::uint8_t* digest) {
    std::ostringstream oss;
    for (int i = 0; i < 20; ++i) {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(digest[i]);
    }
    return oss.str();
}

void sha1Raw(const std::string& data, std::uint8_t out[20]) {
    std::uint32_t h0 = 0x67452301;
    std::uint32_t h1 = 0xEFCDAB89;
    std::uint32_t h2 = 0x98BADCFE;
    std::uint32_t h3 = 0x10325476;
    std::uint32_t h4 = 0xC3D2E1F0;

    std::string msg = data;
    std::uint64_t bitLen = static_cast<std::uint64_t>(msg.size()) * 8;
    msg.push_back(static_cast<char>(0x80));
    while ((msg.size() % 64) != 56) msg.push_back(static_cast<char>(0));
    for (int i = 7; i >= 0; --i) {
        msg.push_back(static_cast<char>((bitLen >> (i * 8)) & 0xFF));
    }

    for (std::size_t chunk = 0; chunk < msg.size(); chunk += 64) {
        std::uint32_t w[80];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<std::uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4])) << 24) |
                   (static_cast<std::uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4 + 1])) << 16) |
                   (static_cast<std::uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4 + 2])) << 8) |
                   (static_cast<std::uint32_t>(static_cast<unsigned char>(msg[chunk + i * 4 + 3])));
        }
        for (int i = 16; i < 80; ++i) {
            w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        }

        std::uint32_t a = h0, b = h1, c = h2, d = h3, e = h4;
        for (int i = 0; i < 80; ++i) {
            std::uint32_t f, k;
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
            std::uint32_t temp = rotl(a, 5) + f + e + k + w[i];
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

    out[0] = static_cast<std::uint8_t>((h0 >> 24) & 0xFF);
    out[1] = static_cast<std::uint8_t>((h0 >> 16) & 0xFF);
    out[2] = static_cast<std::uint8_t>((h0 >> 8) & 0xFF);
    out[3] = static_cast<std::uint8_t>(h0 & 0xFF);
    out[4] = static_cast<std::uint8_t>((h1 >> 24) & 0xFF);
    out[5] = static_cast<std::uint8_t>((h1 >> 16) & 0xFF);
    out[6] = static_cast<std::uint8_t>((h1 >> 8) & 0xFF);
    out[7] = static_cast<std::uint8_t>(h1 & 0xFF);
    out[8] = static_cast<std::uint8_t>((h2 >> 24) & 0xFF);
    out[9] = static_cast<std::uint8_t>((h2 >> 16) & 0xFF);
    out[10] = static_cast<std::uint8_t>((h2 >> 8) & 0xFF);
    out[11] = static_cast<std::uint8_t>(h2 & 0xFF);
    out[12] = static_cast<std::uint8_t>((h3 >> 24) & 0xFF);
    out[13] = static_cast<std::uint8_t>((h3 >> 16) & 0xFF);
    out[14] = static_cast<std::uint8_t>((h3 >> 8) & 0xFF);
    out[15] = static_cast<std::uint8_t>(h3 & 0xFF);
    out[16] = static_cast<std::uint8_t>((h4 >> 24) & 0xFF);
    out[17] = static_cast<std::uint8_t>((h4 >> 16) & 0xFF);
    out[18] = static_cast<std::uint8_t>((h4 >> 8) & 0xFF);
    out[19] = static_cast<std::uint8_t>(h4 & 0xFF);
}

}

std::string Hasher::sha1(const std::string& data) {
    std::uint8_t digest[20];
    sha1Raw(data, digest);
    return toHex(digest);
}

std::string Hasher::hashBlob(const std::string& content) {
    std::string header = "blob " + std::to_string(content.size()) + "\0";
    return sha1(header + content);
}

std::string Hasher::hashCommit(const std::string& parentHash,
                               const MyArrayList<std::pair<std::string, std::string>>& filePairs,
                               const std::string& author,
                               std::int64_t timestamp,
                               const std::string& message) {
    std::ostringstream oss;
    oss << parentHash << "\n";
    for (std::size_t i = 0; i < filePairs.size(); ++i) {
        oss << filePairs.get(i).first << ":" << filePairs.get(i).second << "\n";
    }
    oss << author << "\n" << timestamp << "\n" << message;
    std::string raw = oss.str();
    std::string header = "commit " + std::to_string(raw.size()) + "\0";
    return sha1(header + raw);
}