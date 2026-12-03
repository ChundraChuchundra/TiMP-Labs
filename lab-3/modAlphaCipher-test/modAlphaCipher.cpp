#include "modAlphaCipher.h"

#include <cwctype>
#include <locale>

modAlphaCipher::modAlphaCipher(const std::wstring& skey)
{
    for(unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    key = convert(getValidKey(skey));
    
    int n = 0;
    for (auto e : key) {
    if (e == 0) n++;
    }
    if (2 * n > key.size())
        throw cipher_error("Weak key");
}

inline std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;
    for(auto c : s) {
        result.push_back(alphaNum[c]);
    }
    return result;
}

inline std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;
    for(auto i : v) {
        result.push_back(numAlpha[i]);
    }
    return result;
}

inline std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty key");
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (alphaNum.find(c) == alphaNum.end()) {
            wchar_t upper = std::towupper(c);
            if (alphaNum.find(upper) == alphaNum.end())
                throw cipher_error("Invalid key character");
            c = upper;
        }
    }
    return tmp;
}

inline std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for(auto c : s) {
        if(alphaNum.find(c) != alphaNum.end()) {
            tmp.push_back(c);
        } else {
            wchar_t upper = std::towupper(c);
            if(alphaNum.find(upper) != alphaNum.end()) {
                tmp.push_back(upper);
            }
        }
    }
    if(tmp.empty())
        throw cipher_error("Empty open text");
    return tmp;
}

inline std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if(s.empty())
        throw cipher_error("Empty cipher text");
    for(auto c : s) {
        if(alphaNum.find(c) == alphaNum.end())
            throw cipher_error("Invalid cipher text");
    }
    return s;
}

std::wstring modAlphaCipher::encrypt(const std::wstring& open_text)
{
    std::vector<int> work = convert(getValidOpenText(open_text));
    for(unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text)
{
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for(unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}
