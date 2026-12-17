/**
 * @file modTableCipher.h
 * @brief Заголовочный файл модуля шифра табличной маршрутной перестановки.
 * @details Маршрут записи: по горизонтали слева направо, сверху вниз.
 * Маршрут считывания: сверху вниз, справа налево.
 * Ключ — количество столбцов таблицы.
 */
#pragma once
#include <stdexcept>
#include <string>
#include <vector>
/**
 * @class table_cipher_error
 * @brief Класс исключения для модуля табличного шифра.
 */
class table_cipher_error : public std::invalid_argument
{
public:
    explicit table_cipher_error(const std::string& what_arg)
        : std::invalid_argument(what_arg)
    {
    }
    explicit table_cipher_error(const char* what_arg)
        : std::invalid_argument(what_arg)
    {
    }
};
/**
 * @class modTableCipher
 * @brief Класс, реализующий шифр табличной маршрутной перестановки.
 * @details Ключ (количество столбцов) устанавливается в конструкторе.
 * Работает только с прописными английскими буквами.
 */
class modTableCipher
{
private:
    unsigned keyCols; ///< Количество столбцов (ключ шифра)
    /**
     * @brief Валидация ключа.
     * @param k Значение ключа.
     * @throw table_cipher_error Если ключ <= 0.
     */
    void validateKey(unsigned k);
    /**
     * @brief Валидация открытого текста.
     * @param s Входной текст.
     * @return Валидный текст в верхнем регистре (не-буквы удалены).
     * @throw table_cipher_error Если после очистки текст пустой.
     */
    std::string getValidOpenText(const std::string& s);
    /**
     * @brief Валидация зашифрованного текста.
     * @param s Зашифрованный текст.
     * @return Валидный текст.
     * @throw table_cipher_error Если текст пустой или содержит не-буквы.
     */
    std::string getValidCipherText(const std::string& s);

public:
    modTableCipher() = delete; ///< Запрет конструктора по умолчанию
    /**
     * @brief Конструктор с установкой ключа.
     * @param keyCols Количество столбцов таблицы (> 0).
     * @throw table_cipher_error Если ключ невалиден.
     */
    explicit modTableCipher(unsigned keyCols);
    /**
     * @brief Зашифровывание открытого текста.
     * @param[in] open_text Открытый текст.
     * @return Зашифрованная строка.
     * @throw table_cipher_error Если текст после очистки пустой.
     */
    std::string encrypt(const std::string& open_text);
    /**
     * @brief Расшифровывание зашифрованного текста.
     * @param[in] cipher_text Зашифрованный текст.
     * @return Расшифрованная строка.
     * @throw table_cipher_error Если текст невалиден.
     */
    std::string decrypt(const std::string& cipher_text);
};
