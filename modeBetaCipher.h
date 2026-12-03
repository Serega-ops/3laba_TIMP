#pragma once
#include<string>
#include<stdexcept>

class modeBetaCipher{
private:
    unsigned cols;

public:
    explicit modeBetaCipher(unsigned key);
    std::wstring encrypt(const std::wstring& text);
    std::wstring decrypt(const std::wstring& text);
};
