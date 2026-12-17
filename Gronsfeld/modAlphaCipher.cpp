#include "modAlphaCipher.h"
#include <algorithm>
static wchar_t upper(wchar_t c) {
    if (c >= L'а' && c <= L'я') return c - L'а' + L'А';
    return c == L'ё' ? L'Ё' : c;
}
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (unsigned i = 0; i < numAlpha.size(); i++)
        alphaNum[numAlpha[i]] = i;
    key = convert(getValidKey(skey));
    // ЛР3: больше половины нулевых сдвигов — слабый ключ.
    if (static_cast<size_t>(std::count(key.begin(), key.end(), 0)) > key.size() / 2)
        throw cipher_error("Weak key");
}
std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Empty key");
    std::wstring tmp(s);
    for (auto& c : tmp) {
        c = upper(c);
        if (!alphaNum.count(c)) throw cipher_error("Invalid key");
    }
    return tmp;
}
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (auto c : s) {
        c = upper(c);
        if (alphaNum.count(c)) tmp += c;
    }
    if (tmp.empty()) throw cipher_error("Empty open text");
    return tmp;
}
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) throw cipher_error("Empty cipher text");
    for (auto c : s)
        if (!alphaNum.count(c)) throw cipher_error("Invalid cipher text");
    return s;
}
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    auto work = convert(getValidOpenText(open_text));
    for (unsigned i = 0; i < work.size(); i++)
        work[i] = (work[i] + key[i % key.size()]) % numAlpha.size();
    return convert(work);
}
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    auto work = convert(getValidCipherText(cipher_text));
    for (unsigned i = 0; i < work.size(); i++)
        work[i] = (work[i] + numAlpha.size() - key[i % key.size()]) % numAlpha.size();
    return convert(work);
}
std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (auto c : s) result.push_back(alphaNum.at(c));
    return result;
}
std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (auto i : v) result.push_back(numAlpha[i]);
    return result;
}
