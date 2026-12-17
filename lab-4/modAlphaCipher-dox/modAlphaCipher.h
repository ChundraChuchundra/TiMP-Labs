/**
* @file modAlphaCipher.h
* @brief Заголовочный файл модуля шифрования методом Гронсфельда
* @details Модуль реализует алгоритм шифра Гронсфельда для английского алфавита.
* Поддерживаются операции зашифрования и расшифрования.
* Предусмотрена обработка некорректных входных данных через механизм
исключений.
*/
#pragma once
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
/**
 * @class cipher_error
 * @brief Класс исключения для ошибок модуля шифрования.
 * @details Наследуется от std::invalid_argument. Используется для сигнализации
 * о некорректном ключе, пустом тексте или других ошибках входных данных.
 */
class cipher_error : public std::invalid_argument
{
public:
    /**
     * @brief Конструктор исключения на основе std::string.
     * @param what_arg Сообщение об ошибке.
     */
    explicit cipher_error(const std::string& what_arg)
        : std::invalid_argument(what_arg)
    {
    }
    /**
     * @brief Конструктор исключения на основе C-строки.
     * @param what_arg Сообщение об ошибке.
     */
    explicit cipher_error(const char* what_arg)
        : std::invalid_argument(what_arg)
    {
    }
};
/**
* @class modAlphaCipher
* @brief Класс, реализующий шифрование методом Гронсфельда.
* @details Ключ устанавливается в конструкторе. Для зашифровывания и
расшифровывания
* предназначены методы encrypt() и decrypt().
* Реализация только для английского алфавита (A-Z).
* @warning Все входные данные проходят валидацию. При ошибках возбуждается
cipher_error.
*/
class modAlphaCipher
{
private:
    std::string numAlpha = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"; ///< Алфавит по порядку
    std::map<char, int> alphaNum; ///< Ассоциативный массив "символ → номер"
    std::vector<int> key;         ///< Ключ в числовом представлении
    /**
     * @brief Преобразование строки в целочисленный вектор.
     * @param s Входная строка.
     * @return Вектор номеров символов в алфавите.
     */
    std::vector<int> convert(const std::string& s);
    /**
     * @brief Преобразование целочисленного вектора в строку.
     * @param v Входной вектор номеров.
     * @return Строка, составленная по алфавиту.
     */
    std::string convert(const std::vector<int>& v);
    /**
     * @brief Валидация ключа и приведение к верхнему регистру.
     * @param s Исходная строка ключа.
     * @return Валидный ключ в верхнем регистре.
     * @throw cipher_error Если ключ пустой или содержит недопустимые символы.
     */
    std::string getValidKey(const std::string& s);
    /**
     * @brief Валидация открытого текста.
     * @param s Исходный текст.
     * @return Валидный текст в верхнем регистре (не-буквы удалены).
     * @throw cipher_error Если после очистки текст оказывается пустым.
     */
    std::string getValidOpenText(const std::string& s);
    /**
     * @brief Валидация зашифрованного текста.
     * @param s Зашифрованный текст.
     * @return Валидный текст (без преобразований).
     * @throw cipher_error Если текст пустой или содержит недопустимые символы.
     */
    std::string getValidCipherText(const std::string& s);

public:
    modAlphaCipher() = delete; ///< Запрет конструктора без параметров
    /**
     * @brief Конструктор класса с установкой ключа.
     * @param skey Строка ключа (только английские буквы).
     * @throw cipher_error Если ключ невалиден.
     */
    modAlphaCipher(const std::string& skey);
    /**
     * @brief Зашифровывание открытого текста.
     * @param[in] open_text Открытый текст. Не должен быть пустой строкой.
     * Строчные символы автоматически преобразуются к прописным.
     * Все не-буквы удаляются.
     * @return Зашифрованная строка.
     * @throw cipher_error Если текст после очистки пустой.
     */
    std::string encrypt(const std::string& open_text);
    /**
     * @brief Расшифровывание зашифрованного текста.
     * @param[in] cipher_text Зашифрованный текст. Должен состоять только
     * из прописных английских букв.
     * @return Расшифрованная строка.
     * @throw cipher_error Если текст пустой или содержит недопустимые символы.
     */
    std::string decrypt(const std::string& cipher_text);
};