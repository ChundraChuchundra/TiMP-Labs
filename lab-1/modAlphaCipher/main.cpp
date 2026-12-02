#include <iostream>
#include <string>
#include <locale>
#include <cwctype>
#include "modAlphaCipher.h"
using namespace std;

// Проверка, чтобы строка состояла только из прописных букв русского алфавита
bool isValid(const wstring& s) {
    wstring alpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    for (auto c : s) {
        bool found = false;
        for (auto a : alpha) {
            if (c == a) {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    return !s.empty();
}

int main(int argc, char** argv) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    wcout.imbue(locale("ru_RU.UTF-8"));

    wstring key;
    wstring text;
    unsigned int op;

    wcout << L"Шифр готов. Введите ключ: ";
    wcin >> key;

    if (!isValid(key)) {
        wcerr << L"Ключ некорректен\n";
        return 1;
    }

    wcout << L"Ключ загружен\n";
    modAlphaCipher cipher(key);

    do {
        wcout << L"Шифр готов. Введите операцию (0-выход, 1-шифр, 2-расшифр): ";
        wcin >> op;

        if (op > 2) {
            wcout << L"Недопустимая операция\n";
        } else if (op > 0) {
            wcout << L"Шифр готов. Введите текст: ";
            wcin >> text;

            if (isValid(text)) {
                if (op == 1) {
                    wcout << L"Зашифрованный текст: " << cipher.encrypt(text) << endl;
                } else {
                    wcout << L"Расшифрованный текст: " << cipher.decrypt(text) << endl;
                }
            } else {
                wcout << L"Операция отменена: некорректный текст\n";
            }
        }
    } while (op != 0);

    return 0;
}