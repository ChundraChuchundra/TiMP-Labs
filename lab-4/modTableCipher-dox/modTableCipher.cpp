/**
 * @file modTableCipher.cpp
 * @brief Реализация модуля шифра табличной маршрутной перестановки.
 */
#include "modTableCipher.h"

#include <algorithm>
#include <cctype>
#include <vector>
modTableCipher::modTableCipher(unsigned keyCols)
{
    validateKey(keyCols);
    this->keyCols = keyCols;
}
void modTableCipher::validateKey(unsigned k)
{
    if(k == 0)
        throw table_cipher_error("Key must be > 0");
}
std::string modTableCipher::getValidOpenText(const std::string& s)
{
    std::string tmp;
    for(auto c : s) {
        if(isalpha(c)) {
            if(islower(c))
                tmp.push_back(toupper(c));
            else
                tmp.push_back(c);
        }
    }
    if(tmp.empty())
        throw table_cipher_error("Empty open text");
    return tmp;
}
std::string modTableCipher::getValidCipherText(const std::string& s)
{
    if(s.empty())
        throw table_cipher_error("Empty cipher text");
    for(auto c : s) {
        if(!isupper(c))
            throw table_cipher_error(std::string("Invalid cipher text: ") + s);
    }
    return s;
}
std::string modTableCipher::encrypt(const std::string& open_text)
{
    std::string text = getValidOpenText(open_text);
    // Дополняем текст до кратного keyCols
    while(text.size() % keyCols != 0)
        text.push_back('X');
    unsigned rows = text.size() / keyCols;
    // Заполняем таблицу: запись по строкам слева направо, сверху вниз
    std::vector<std::string> table(rows);
    for(unsigned i = 0; i < rows; i++) {
        table[i] = text.substr(i * keyCols, keyCols);
    }
    // Считывание: сверху вниз, справа налево (по столбцам от последнего к первому)
    std::string result;
    for(int col = keyCols - 1; col >= 0; col--) {
        for(unsigned row = 0; row < rows; row++) {
            result.push_back(table[row][col]);
        }
    }
    return result;
}
std::string modTableCipher::decrypt(const std::string& cipher_text)
{
    std::string text = getValidCipherText(cipher_text);
    if(text.size() % keyCols != 0)
        throw table_cipher_error("Cipher text length is not divisible by key");
    unsigned rows = text.size() / keyCols;
    // Восстанавливаем таблицу: считывание шифротекста — по столбцам справа налево
    std::vector<std::string> table(rows, std::string(keyCols, ' '));
    unsigned idx = 0;
    for(int col = keyCols - 1; col >= 0; col--) {
        for(unsigned row = 0; row < rows; row++) {
            table[row][col] = text[idx++];
        }
    }
    // Чтение открытого текста: по строкам слева направо
    std::string result;
    for(unsigned row = 0; row < rows; row++) {
        result += table[row];
    }
    return result;
}