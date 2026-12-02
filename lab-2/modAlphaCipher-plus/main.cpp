#include <iostream>
#include <string>
#include <locale>
#include "modAlphaCipher.h"
using namespace std;

void check(const wstring& Text, const wstring& key, bool destructCipherText = false) {
    try {
        modAlphaCipher cipher(key);
        wstring cipherText = cipher.encrypt(Text);
        if (destructCipherText)
            cipherText.front() = std::towlower(cipherText.front());
        wstring decryptedText = cipher.decrypt(cipherText);

        wcout << L"Ключ: " << key << endl;
        wcout << L"Исходный: " << Text << endl;
        wcout << L"Зашифрованный: " << cipherText << endl;
        wcout << L"Расшифрованный: " << decryptedText << endl;
        wcout << L"Результат: " << (Text == decryptedText ? L"OK" : L"ERR") << endl << endl;
    } catch (const cipher_error& e) {
        wcerr << L"Ошибка: " << e.what() << endl << endl;
    }
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    // Позитивные сценарии
    check(L"ПРИВЕТМИР", L"КЛЮЧ");
    check(L"Привет Мир", L"ключ");
    check(L"АБВГДЕЖЗИК", L"АБВГДЕЖЗИК");

    // Негативные сценарии
    check(L"ПРИВЕТ", L"");
    check(L"ПРИВЕТ", L"КЛЮЧ123");
    check(L"", L"КЛЮЧ");
    check(L"ПРИВЕТ", L"КЛЮЧ", true);

    return 0;
}