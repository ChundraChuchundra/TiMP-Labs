#pragma once
#include <string>
#include <vector>

class modTableCipher {
private:
    unsigned int numCols;

    std::vector<std::vector<wchar_t>> toMatrix(const std::wstring& s, unsigned int rows, unsigned int cols);
    std::wstring fromMatrix(const std::vector<std::vector<wchar_t>>& matrix);

public:
    modTableCipher() = delete;
    explicit modTableCipher(unsigned int numCols);

    std::wstring encrypt(const std::wstring& open_text);
    std::wstring decrypt(const std::wstring& cipher_text);
};