#pragma once
#include <string>
#include <vector>
#include <stdexcept>

class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg)
        : std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg)
        : std::invalid_argument(what_arg) {}
};

class modTableCipher {
private:
    unsigned int numCols;

    std::vector<std::vector<wchar_t>> toMatrix(
        const std::wstring& s, unsigned int rows, unsigned int cols);
    std::wstring fromMatrix(const std::vector<std::vector<wchar_t>>& matrix);

    std::wstring getValidOpenText(const std::wstring& s);
    std::wstring getValidCipherText(const std::wstring& s);

public:
    modTableCipher() = delete;
    explicit modTableCipher(unsigned int numCols);
    std::wstring encrypt(const std::wstring& open_text);
    std::wstring decrypt(const std::wstring& cipher_text);
};