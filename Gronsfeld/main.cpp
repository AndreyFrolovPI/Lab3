#include <iostream>
#include <locale>
#include "modAlphaCipher.h"
using namespace std;
void check(const wstring& text, const wstring& key,
           bool destructCipherText = false) {
    wcout << L"key=" << key << L"; text=" << text << endl;
    try {
        modAlphaCipher cipher(key);
        auto cipherText = cipher.encrypt(text);
        wcout << cipherText << endl;
        if (destructCipherText) cipherText.front() = L'а';
        wcout << cipher.decrypt(cipherText) << endl;
    } catch (const cipher_error& e) {
        wcout << L"Error: " << e.what() << endl;
    }
}
int main() {
    setlocale(LC_ALL, "");
    check(L"ПРОГРАММИРОВАНИЕ", L"КЛЮЧ");
    check(L"Привет, мир!", L"секрет");
    check(L"ПРИВЕТ", L"");
    check(L"ПРИВЕТ", L"КЛЮЧ123");
    check(L"123", L"ПАРОЛЬ");
    check(L"ПРИВЕТ", L"КЛЮЧ", true);
    try { modAlphaCipher(L"КЛЮЧ").decrypt(L""); }
    catch (const cipher_error& e) { wcout << e.what() << endl; }
}
