#pragma once
#include "cipher_error.h"
#include <vector>
class RouteCipher {
private:
    int cols;
public:
    explicit RouteCipher(int key);
    std::wstring encrypt(const std::wstring& text);
    std::wstring decrypt(const std::wstring& cipher_text);
};
