#include "modTableCipher.h"

#include <UnitTest++/UnitTest++.h>
#include <codecvt>
#include <iostream>
#include <locale>

// Перегрузка оператора вывода
namespace std
{
ostream& operator<<(ostream& os, const wstring& ws)
{
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    try {
        return os << converter.to_bytes(ws);
    } catch(...) {
        return os << "[invalid wstring]";
    }
}
}
struct Cols3_fixture {
    modTableCipher* p;
    Cols3_fixture() { p = new modTableCipher(3); }
    ~Cols3_fixture() { delete p; }
};
struct Cols2_fixture {
    modTableCipher* p;
    Cols2_fixture() { p = new modTableCipher(2); }
    ~Cols2_fixture() { delete p; }
};
SUITE(TableKeyTest)
{
    TEST(ValidKey)
    {
        modTableCipher cp(3);
        CHECK(true); //1.1
    }
    TEST(LargeKey)
    {
        modTableCipher cp(100);
        CHECK(true); //1.2
    }
    TEST(ZeroKey) { CHECK_THROW(modTableCipher cp(0), cipher_error); } //1.3
}
SUITE(TableEncryptTest)
{
    TEST_FIXTURE(Cols3_fixture, ShortText)
    {
        CHECK_EQUAL(L"ВЕБДАГ", p->encrypt(L"АБВГДЕ"));
    } //2.1
    TEST_FIXTURE(Cols2_fixture, LongText)
    {
        CHECK_EQUAL(L"РВТИ ПИЕМР", p->encrypt(L"ПРИВЕТМИР"));
    } //2.2
    TEST_FIXTURE(Cols3_fixture, EmptyText) { CHECK_THROW(p->encrypt(L""), cipher_error); } //2.3
    TEST_FIXTURE(Cols3_fixture, TextWithSpaces)
    {
        CHECK_EQUAL(L"ИТИ РЕМ ПВ Р", p->encrypt(L"ПРИВЕТ МИР"));
    } //2.4
    TEST_FIXTURE(Cols3_fixture, TextWithNumbers)
    {
        CHECK_EQUAL(L"ИТ3РЕ2ПВ1", p->encrypt(L"ПРИВЕТ123"));
    } //2.5
}
SUITE(TableDecryptTest)
{
    TEST_FIXTURE(Cols3_fixture, ShortText)
    {
        CHECK_EQUAL(L"АБВГДЕ", p->decrypt(L"ВЕБДАГ"));
    } //3.1
    TEST_FIXTURE(Cols2_fixture, LongText)
    {
        std::wstring result = p->decrypt(L"РВТИ ПИЕМР");
        CHECK_EQUAL(L"ПРИВЕТМИР", result.substr(0, 9)); //3.2
    }
    TEST_FIXTURE(Cols3_fixture, EmptyText) { CHECK_THROW(p->decrypt(L""), cipher_error); } //3.3
    TEST_FIXTURE(Cols3_fixture, TextWithSpaces)
    {
        std::wstring result = p->decrypt(L"ИТИ РЕМ ПВ Р");
        CHECK_EQUAL(L"ПРИВЕТ МИР", result.substr(0, 10)); //3.4
    }
    TEST_FIXTURE(Cols3_fixture, TextWithNumbers)
    {
        CHECK_EQUAL(L"ПРИВЕТ123", p->decrypt(L"ИТ3РЕ2ПВ1")); //3.5
    }
}
