#include <iostream>
#include <sstream>
#include <locale>
#include "RouteCipher.h"
using namespace std;
int readInt(const wstring& prompt) {
    wcout << prompt;
    wstring line;
    if (!getline(wcin, line)) throw runtime_error("End of input");
    wistringstream in(line);
    int value; wchar_t extra;
    if (!(in >> value) || (in >> extra))
        throw cipher_error("Expected integer");
    return value;
}
int main() {
    setlocale(LC_ALL, "");
    while (wcin) {
        try {
            RouteCipher cipher(readInt(L"Ключ: "));
            while (wcin) {
                try {
                    int op = readInt(L"0-выход, 1-шифр, 2-дешифр: ");
                    if (op == 0) return 0;
                    if (op != 1 && op != 2)
                        throw cipher_error("Invalid operation");
                    wcout << L"Текст: ";
                    wstring text;
                    if (!getline(wcin, text)) return 0;
                    wcout << (op == 1 ? cipher.encrypt(text)
                                      : cipher.decrypt(text)) << endl;
                } catch (const cipher_error& e) {
                    wcout << L"Error: " << e.what() << endl;
                }
            }
        } catch (const cipher_error& e) {
            wcout << L"Error: " << e.what() << endl;
        } catch (const runtime_error&) { return 0; }
    }
}
