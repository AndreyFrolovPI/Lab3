#include <UnitTest++/UnitTest++.h>
#include "RouteCipher.h"
#include <codecvt>
#include <locale>

// CHECK_EQUAL выводит обычные строки UTF-8, а шифраторы используют wstring.
static std::string utf8(const std::wstring& s) {
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>().to_bytes(s);
}

struct CipherFixture {
    RouteCipher cipher{3};
};

SUITE(KeyTest) {
    TEST(ValidKey) {
        CHECK_EQUAL(utf8(L"ВЕБДАГ"), utf8(RouteCipher(3).encrypt(L"АБВГДЕ")));
    }
    TEST(ZeroKey) {
        CHECK_THROW(RouteCipher cp(0), cipher_error);
    }
    TEST(NegativeKey) {
        CHECK_THROW(RouteCipher cp(-3), cipher_error);
    }
    TEST(OneColumn) {
        CHECK_EQUAL(utf8(L"АБВ"), utf8(RouteCipher(1).encrypt(L"АБВ")));
    }
    TEST(KeyLargerThanText) {
        CHECK_EQUAL(utf8(L"ВБА"), utf8(RouteCipher(10).encrypt(L"АБВ")));
    }
}

SUITE(EncryptTest) {
    TEST_FIXTURE(CipherFixture, FullTable) {
        CHECK_EQUAL(utf8(L"ВЕБДАГ"), utf8(cipher.encrypt(L"АБВГДЕ")));
    }
    TEST_FIXTURE(CipherFixture, IncompleteTable) {
        CHECK_EQUAL(utf8(L"ВЕБДАГЖ"), utf8(cipher.encrypt(L"АБВГДЕЖ")));
    }
    TEST_FIXTURE(CipherFixture, SingleChar) {
        CHECK_EQUAL(utf8(L"Ё"), utf8(cipher.encrypt(L"Ё")));
    }
    TEST_FIXTURE(CipherFixture, MixedText) {
        CHECK_EQUAL(utf8(L"б? 2А!"), utf8(cipher.encrypt(L"А б!2?")));
    }
    TEST_FIXTURE(CipherFixture, EmptyString) {
        CHECK_THROW(cipher.encrypt(L""), cipher_error);
    }
    TEST(OneColumn) {
        CHECK_EQUAL(utf8(L"Привет!"), utf8(RouteCipher(1).encrypt(L"Привет!")));
    }
    TEST(WideTable) {
        CHECK_EQUAL(utf8(L"ВБА"), utf8(RouteCipher(10).encrypt(L"АБВ")));
    }
    TEST(FiveColumns) {
        CHECK_EQUAL(utf8(L"ЕВИРПТ"), utf8(RouteCipher(5).encrypt(L"ПРИВЕТ")));
    }
}

SUITE(DecryptTest) {
    TEST_FIXTURE(CipherFixture, FullTable) {
        CHECK_EQUAL(utf8(L"АБВГДЕ"), utf8(cipher.decrypt(L"ВЕБДАГ")));
    }
    TEST_FIXTURE(CipherFixture, IncompleteTable) {
        CHECK_EQUAL(utf8(L"АБВГДЕЖ"), utf8(cipher.decrypt(L"ВЕБДАГЖ")));
    }
    TEST_FIXTURE(CipherFixture, SingleChar) {
        CHECK_EQUAL(utf8(L"Ё"), utf8(cipher.decrypt(L"Ё")));
    }
    TEST_FIXTURE(CipherFixture, MixedText) {
        CHECK_EQUAL(utf8(L"А б!2?"), utf8(cipher.decrypt(L"б? 2А!")));
    }
    TEST_FIXTURE(CipherFixture, EmptyString) {
        CHECK_THROW(cipher.decrypt(L""), cipher_error);
    }
    TEST(OneColumn) {
        CHECK_EQUAL(utf8(L"Привет!"), utf8(RouteCipher(1).decrypt(L"Привет!")));
    }
    TEST(WideTable) {
        CHECK_EQUAL(utf8(L"АБВ"), utf8(RouteCipher(10).decrypt(L"ВБА")));
    }
    TEST(FiveColumns) {
        CHECK_EQUAL(utf8(L"ПРИВЕТ"), utf8(RouteCipher(5).decrypt(L"ЕВИРПТ")));
    }
}

int main() {
    return UnitTest::RunAllTests();
}
