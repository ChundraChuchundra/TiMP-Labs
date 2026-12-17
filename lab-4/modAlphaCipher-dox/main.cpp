/**
 * @file main.cpp
 * @brief Главный модуль — пользовательский интерфейс шифра Гронсфельда.
 */
#include "modAlphaCipher.h"

#include <cctype>
#include <iostream>
using namespace std;
/**
 * @brief Проверка строки на валидность (только прописные буквы).
 * @param s Проверяемая строка.
 * @return true, если строка валидна.
 */
bool isValid(const string& s)
{
    for(auto c : s)
        if(!isalpha(c) || !isupper(c))
            return false;
    return true;
}
/**
 * @brief Точка входа в программу.
 * @param argc Количество аргументов командной строки.
 * @param argv Массив аргументов.
 * @return Код возврата (0 — успех).
 */
int main(int argc, char** argv)
{
    string key, text;
    unsigned op;
    cout << "Cipher ready. Input key: ";
    cin >> key;
    try {
        modAlphaCipher cipher(key);
        cout << "Key loaded\n";
        do {
            cout << "Cipher ready. Input operation (0-exit, 1-encrypt, 2-decrypt): ";
            cin >> op;
            if(op > 2) {
                cout << "Illegal operation\n";
            } else if(op > 0) {
                cout << "Cipher ready. Input text: ";
                cin >> text;
                try {
                    if(op == 1)
                        cout << "Encrypted text: " << cipher.encrypt(text) << endl;
                    else
                        cout << "Decrypted text: " << cipher.decrypt(text) << endl;
                } catch(const cipher_error& e) {
                    cerr << "Error: " << e.what() << endl;
                }
            }
        } while(op != 0);
    } catch(const cipher_error& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}