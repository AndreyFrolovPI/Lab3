#include "RouteCipher.h"
#include <algorithm>
RouteCipher::RouteCipher(int key) {
    if (key <= 0) throw cipher_error("Key must be greater than 0");
    cols = key;
}
std::wstring RouteCipher::encrypt(const std::wstring& text) {
    if (text.empty()) throw cipher_error("Empty open text");
    size_t n = text.size();
    size_t k = std::min(n, static_cast<size_t>(cols));
    size_t rows = 1 + (n - 1) / k;
    std::wstring result;
    for (size_t c = k; c-- > 0;) {
        for (size_t r = 0; r < rows; ++r) {
            if (r <= (n - 1 - c) / k)
                result += text[r * k + c];
        }
    }
    return result;
}
std::wstring RouteCipher::decrypt(const std::wstring& cipher_text) {
    if (cipher_text.empty()) throw cipher_error("Empty cipher text");
    size_t n = cipher_text.size();
    size_t k = std::min(n, static_cast<size_t>(cols));
    size_t rows = 1 + (n - 1) / k;
    std::vector<std::wstring> grid_cols(k);
    size_t cipher_idx = 0;
    for (size_t c = k; c-- > 0;) {
        size_t col_len = 1 + (n - 1 - c) / k;
        for (size_t r = 0; r < col_len; ++r)
            grid_cols[c] += cipher_text[cipher_idx++];
    }
    std::wstring result;
    for (size_t r = 0; r < rows; ++r)
        for (size_t c = 0; c < k; ++c)
            if (r < grid_cols[c].size()) result += grid_cols[c][r];
    return result;
}
