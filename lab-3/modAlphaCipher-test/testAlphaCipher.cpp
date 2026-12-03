#include <UnitTest++/UnitTest++.h>
#include "modAlphaCipher.h"
#include <iostream>
#include <codecvt>
#include <locale>

// Перегрузка оператора вывода
namespace std {
    ostream& operator<<(ostream& os, const wstring& ws) {
        wstring_convert<codecvt_utf8<wchar_t>> converter;
        try {
            return os << converter.to_bytes(ws);
        } catch (...) {
            return os << "[invalid wstring]";
        }
    }
}

// Фикстура для тестов с ключом "Б"
struct KeyB_fixture {
    modAlphaCipher* p;
    KeyB_fixture() {
        p = new modAlphaCipher(L"Б");
    }
    ~KeyB_fixture() {
        delete p;
    }
};

// Тестовый сценарий для конструктора
SUITE(KeyTest) {
    TEST(ValidKey) {
        CHECK_EQUAL(L"БВГБВ", modAlphaCipher(L"БВГ").encrypt(L"ААААА"));
    } //1.1
    
    TEST(LongKey) {
        CHECK_EQUAL(L"АБВГДЕЁЖЗИ", modAlphaCipher(L"АБВГДЕЁЖЗИЙКЛМНО").encrypt(L"АААААААААА"));
    } //1.2
    
    TEST(LowCaseKey) {
        CHECK_EQUAL(L"БВГБВ", modAlphaCipher(L"бвг").encrypt(L"ААААА"));
    } //1.3
    
    TEST(DigitsInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б1"), cipher_error);
    } //1.4
    
    TEST(PunctuationInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б,В"), cipher_error);
    } //1.5
    
    TEST(WhitespaceInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б  В"), cipher_error);
    } //1.6
    
    TEST(EmptyKey) {
        CHECK_THROW(modAlphaCipher cp(L""), cipher_error);
    } //1.7
    
    TEST(WeakKey) {
        CHECK_THROW(modAlphaCipher cp(L"ААА"), cipher_error);
    } //1.8
}

// Тестовый сценарий для метода encrypt
SUITE(EncryptTest) {
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK_EQUAL(L"РСЙГЁУ", p->encrypt(L"ПРИВЕТ"));
    } //2.1
    
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_EQUAL(L"РСЙГЁУ", p->encrypt(L"привет"));
    } //2.2
    
    TEST_FIXTURE(KeyB_fixture, StringWithWhitespace) {
        CHECK_EQUAL(L"РСЙГЁУ", p->encrypt(L"ПРИ ВЕТ"));
    } //2.3
    
    TEST_FIXTURE(KeyB_fixture, StringWithNumbers) {
        CHECK_EQUAL(L"РСЙГЁУ", p->encrypt(L"ПРИВЕТ123"));
    } //2.4
    
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    } //2.5
    
    TEST_FIXTURE(KeyB_fixture, NoAlphaString) {
        CHECK_THROW(p->encrypt(L"12345"), cipher_error);
    } //2.6
    
    TEST(MaxShiftKey) {
        CHECK_EQUAL(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ", 
                    modAlphaCipher(L"Я").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"));
    } //2.7
}

// Тестовый сценарий для метода decrypt
SUITE(DecryptTest) {
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK_EQUAL(L"ПРИВЕТ", p->decrypt(L"РСЙГЁУ"));
    } //3.1
    
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_THROW(p->decrypt(L"рсйгёу"), cipher_error);
    } //3.2
    
    TEST_FIXTURE(KeyB_fixture, WhitespaceString) {
        CHECK_THROW(p->decrypt(L"РСЙ ГЁУ"), cipher_error);
    } //3.3
    
    TEST_FIXTURE(KeyB_fixture, DigitsString) {
        CHECK_THROW(p->decrypt(L"РСЙГЁУ123"), cipher_error);
    } //3.4
    
    TEST_FIXTURE(KeyB_fixture, PunctString) {
        CHECK_THROW(p->decrypt(L"РСЙГ,ЁУ"), cipher_error);
    } //3.5
    
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    } //3.6
    
    TEST(MaxShiftKey) {
        CHECK_EQUAL(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", 
                    modAlphaCipher(L"Я").decrypt(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ"));
    } //3.7
}
