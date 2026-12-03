#include "modeBetaCipher.h"
#include<vector>
using namespace std;

modeBetaCipher::modeBetaCipher(unsigned key){
    if(key< 2)
        throw invalid_argument("Ключ должен быть>= 2");
    cols= key;
}

wstring modeBetaCipher::encrypt(const wstring& text){
    if(text.empty())
        throw invalid_argument("Пустой текст нельзя зашифровать");

    unsigned n= text.size();
    unsigned rows=(n+ cols- 1)/ cols;

    vector<vector<wchar_t>> table(rows, vector<wchar_t>(cols, L'_'));

    unsigned k= 0;
    for(unsigned r= 0; r< rows; r++)
        for(unsigned c= 0; c< cols; c++)
            if(k< n)
                table[r][c]= text[k++];

    wstring result;
    for(int c= cols- 1; c>= 0; c--)
        for(unsigned r= 0; r< rows; r++)
            if(table[r][c]!= L'_')
                result.push_back(table[r][c]);

    return result;
}

wstring modeBetaCipher::decrypt(const wstring& text){
    if(text.empty())
        throw invalid_argument("Пустой текст нельзя расшифровать");

    unsigned n= text.size();
    unsigned rows=(n+ cols- 1)/ cols;
    unsigned fullCols= n% cols;

    vector<unsigned> colHeights(cols, rows);
    if(fullCols!= 0)
        for(unsigned c= 0; c< cols- fullCols; c++)
            colHeights[cols- 1- c]--;

    vector<vector<wchar_t>> table(rows, vector<wchar_t>(cols, L'_'));
    unsigned k= 0;
    for(int c= cols- 1; c>= 0; c--)
        for(unsigned r= 0; r< colHeights[c]; r++)
            table[r][c]= text[k++];

    wstring result;
    for(unsigned r= 0; r< rows; r++)
        for(unsigned c= 0; c< cols; c++)
            if(table[r][c]!= L'_')
                result.push_back(table[r][c]);

    return result;
}
