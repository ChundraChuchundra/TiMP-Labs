#include "modTableCipher.h"
#include <cmath>
#include <cwctype>

modTableCipher::modTableCipher(unsigned int numCols) {
    if (numCols == 0)
        throw cipher_error("numCols must be greater than 0");
    this->numCols = numCols;
}

std::vector<std::vector<wchar_t>> modTableCipher::toMatrix(
    const std::wstring& s, unsigned int rows, unsigned int cols) {
    std::vector<std::vector<wchar_t>> matrix(rows, std::vector<wchar_t>(cols, L' '));
    unsigned int idx = 0;
    for (unsigned int i = 0; i < rows; i++) {
        for (unsigned int j = 0; j < cols; j++) {
            if (idx < s.length()) {
                matrix[i][j] = s[idx++];
            }
        }
    }
    return matrix;
}

std::wstring modTableCipher::fromMatrix(
    const std::vector<std::vector<wchar_t>>& matrix) {
    std::wstring result;
    for (const auto& row : matrix) {
        for (wchar_t c : row) {
            result += c;
        }
    }
    return result;
}

inline std::wstring modTableCipher::getValidOpenText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty open text");
    return s;
}

inline std::wstring modTableCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty cipher text");
    return s;
}

std::wstring modTableCipher::encrypt(const std::wstring& open_text) {
    std::wstring validText = getValidOpenText(open_text);
    unsigned int numRows = std::ceil(static_cast<double>(validText.length()) / numCols);
    auto matrix = toMatrix(validText, numRows, numCols);
    std::wstring result;
    for (int j = numCols - 1; j >= 0; j--) {
        for (unsigned int i = 0; i < numRows; i++) {
            result += matrix[i][j];
        }
    }
    return result;
}

std::wstring modTableCipher::decrypt(const std::wstring& cipher_text) {
    std::wstring validText = getValidCipherText(cipher_text);
    unsigned int numRows = std::ceil(static_cast<double>(validText.length()) / numCols);
    std::vector<std::vector<wchar_t>> matrix(numRows, std::vector<wchar_t>(numCols, L' '));
    unsigned int idx = 0;
    for (int j = numCols - 1; j >= 0; j--) {
        for (unsigned int i = 0; i < numRows; i++) {
            if (idx < validText.length()) {
                matrix[i][j] = validText[idx++];
            }
        }
    }
    return fromMatrix(matrix);
}