#include <iostream>
#include <string>
#include <locale>
#include "modTableCipher.h"

using namespace std;

void check(const wstring& text, unsigned int numCols) {
    modTableCipher cipher(numCols);
    wstring cipherText = cipher.encrypt(text);
    wstring decryptedText = cipher.decrypt(cipherText);

    decryptedText = decryptedText.substr(0, text.length());

    wcout << L"Исходный текст: " << text << endl;
    wcout << L"Ключ (столбцов): " << numCols << endl;
    wcout << L"Зашифрованный: " << cipherText << endl;
    wcout << L"Расшифрованный: " << decryptedText << endl;
    wcout << L"Результат: " << (text == decryptedText ? L"OK" : L"ERR") << endl << endl;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    wcout.imbue(locale("ru_RU.UTF-8"));

    wcout << L"Тестирование шифра табличной маршрутной перестановки" << endl << endl;

    check(L"ПРИВЕТМИР", 3);
    check(L"HELLO", 2);
    check(L"АБВГДЕЖЗИК", 3);

    wcout << L"Пользовательский режим" << endl;
    unsigned int numCols;
    wcout << L"Введите количество столбцов (ключ): ";
    wcin >> numCols;

    modTableCipher cipher(numCols);
    wcout << L"Ключ установлен: " << numCols << L" столбцов" << endl;

    unsigned int op;
    do {
        wcout << L"\nОперация (0-выход, 1-шифр, 2-расшифр): ";
        wcin >> op;
        
        if (op > 2) {
            wcout << L"Недопустимая операция" << endl;
        } else if (op > 0) {
            wstring text;
            wcout << L"Введите текст: ";
            wcin.ignore();
            getline(wcin, text);
            
            if (op == 1) {
                wcout << L"Зашифрованный текст: " << cipher.encrypt(text) << endl;
            } else {
                wcout << L"Расшифрованный текст: " << cipher.decrypt(text) << endl;
            }
        }
    } while (op != 0);

    return 0;
}