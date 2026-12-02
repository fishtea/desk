#include "hash_provider.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
#endif

namespace aifm {
std::string sha256_file(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary); if (!input) return {};
#ifdef _WIN32
    BCRYPT_ALG_HANDLE algorithm = nullptr; BCRYPT_HASH_HANDLE hash = nullptr; PUCHAR object = nullptr;
    DWORD object_size = 0, data_size = 0; std::string result;
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) return {};
    if (BCryptGetProperty(algorithm, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&object_size), sizeof(object_size), &data_size, 0) != 0) { BCryptCloseAlgorithmProvider(algorithm, 0); return {}; }
    object = new UCHAR[object_size];
    if (BCryptCreateHash(algorithm, &hash, object, object_size, nullptr, 0, 0) != 0) { delete[] object; BCryptCloseAlgorithmProvider(algorithm, 0); return {}; }
    char buffer[1024 * 1024];
    while (input.read(buffer, sizeof(buffer)) || input.gcount()) if (BCryptHashData(hash, reinterpret_cast<PUCHAR>(buffer), static_cast<ULONG>(input.gcount()), 0) != 0) { BCryptDestroyHash(hash); delete[] object; BCryptCloseAlgorithmProvider(algorithm, 0); return {}; }
    UCHAR digest[32]{};
    if (BCryptFinishHash(hash, digest, sizeof(digest), 0) == 0) { std::ostringstream out; for (const auto byte : digest) out << std::hex << std::setw(2) << std::setfill('0') << static_cast<unsigned int>(byte); result = out.str(); }
    BCryptDestroyHash(hash); delete[] object; BCryptCloseAlgorithmProvider(algorithm, 0); return result;
#else
    return {};
#endif
}
}







