#include "modeAlphaCipher.h"

modAlphaCipher::modAlphaCipher(const std::wstring& skey){
    for(unsigned i= 0; i< numAlpha.size(); i++)
        alphaNum[numAlpha[i]]= i;

    if(skey.empty())
        throw std::invalid_argument("Пустой ключ недопустим");

    key= convert(skey);
}

std::wstring modAlphaCipher::encrypt(const std::wstring& open_text){
    if(open_text.empty())
        throw std::invalid_argument("Пустой текст нельзя зашифровать");

    std::vector<int> work= convert(open_text);
    for(unsigned i= 0; i< work.size(); i++)
        work[i]=(work[i]+ key[i% key.size()])% alphaNum.size();
    
    return convert(work);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text){
    if(cipher_text.empty())
        throw std::invalid_argument("Пустой текст нельзя расшифровать");

    std::vector<int> work= convert(cipher_text);
    for(unsigned i= 0; i< work.size(); i++)
        work[i]=(work[i]+ alphaNum.size()- key[i% key.size()])% alphaNum.size();
    
    return convert(work);
}

std::vector<int> modAlphaCipher::convert(const std::wstring& s){
    std::vector<int> result;
    for(auto c: s){
        auto it= alphaNum.find(c);
        if(it== alphaNum.end())
            throw std::invalid_argument("Текст содержит недопустимые символы");
        result.push_back(it->second);
    }
    return result;
}

std::wstring modAlphaCipher::convert(const std::vector<int>& v){
    std::wstring result;
    for(auto i: v)
        result.push_back(numAlpha[i]);
    return result;
}
