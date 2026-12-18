/**
 * @file modeAlphaCipher.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 18.12.2026
 * @brief Модуль шифрования русскоязычных сообщений методом Гронсфельда.
 * @details Реализует шифр Гронсфельда для русского алфавита (32 буквы: А-Я).
 * Алгоритм шифрования заключается в циклическом сложении числовых кодов символов
 * открытого текста с кодами символов ключа по модулю 32.
 */
#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

/**
 * @class cipher_error
 * @brief Исключение, возбуждаемое при ошибках в модуле шифрования.
 * @details Наследуется от std::invalid_argument.
 */
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @class modeAlphaCipher
 * @brief Класс для шифрования и дешифрования методом Гронсфельда.
 * @details Ключ устанавливается в конструкторе. Для зашифровывания и
 * расшифровывания предназначены методы encrypt и decrypt.
 */
class modeAlphaCipher {
private:
    std::string numAlpha = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Строка с алфавитом по порядку
    std::map<char, int> alphaNum; ///< Ассоциативный массив "номер по символу"
    std::vector<int> key; ///< Ключ в числовом виде

    std::vector<int> convert(const std::string& s) const; ///< Преобразование строки в числовой вектор
    std::string convert(const std::vector<int>& v) const; ///< Преобразование числового вектора в строку
    std::string getValidKey(const std::string& s) const; ///< Валидация ключа
    std::string getValidOpenText(const std::string& s) const; ///< Валидация открытого текста
    std::string getValidCipherText(const std::string& s) const; ///< Валидация зашифрованного текста

public:
    modeAlphaCipher() = delete; ///< Конструктор по умолчанию запрещен

    /**
     * @brief Конструктор с инициализацией ключа.
     * @param skey Строка ключа шифрования (только заглавные русские буквы).
     * @throw cipher_error если ключ пустой или содержит недопустимые символы.
     */
    modeAlphaCipher(const std::string& skey);

    /**
     * @brief Зашифрование открытого текста.
     * @param open_text Открытый текст (только заглавные русские буквы).
     * @return Зашифрованная строка.
     * @throw cipher_error если текст пустой или содержит недопустимые символы.
     */
    std::string encrypt(const std::string& open_text);

    /**
     * @brief Расшифрование зашифрованного текста.
     * @param cipher_text Зашифрованный текст (только заглавные русские буквы).
     * @return Исходная строка.
     * @throw cipher_error если текст пустой или содержит недопустимые символы.
     */
    std::string decrypt(const std::string& cipher_text);
};
