/**
 * @file modeBetaCipher.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 18.12.2026
 * @brief Модуль шифрования методом табличной маршрутной перестановки.
 * @details Ключом является количество столбцов таблицы (целое число >= 2).
 * Открытый текст записывается в таблицу по строкам слева направо, сверху вниз.
 * Зашифрованный текст получается чтением таблицы по столбцам справа налево, сверху вниз.
 */
#pragma once
#include <string>
#include <vector>
#include <stdexcept>

/**
 * @class modeBetaCipher
 * @brief Класс для шифрования и дешифрования методом маршрутной перестановки.
 * @details Ключ устанавливается в конструкторе.
 */
class modeBetaCipher {
private:
    int key; ///< Количество столбцов таблицы (ключ)
    std::string getValidText(const std::string& s) const; ///< Валидация текста

public:
    /**
     * @brief Конструктор с инициализацией ключа.
     * @param numColumns Количество столбцов (должно быть >= 2).
     * @throw std::invalid_argument если ключ < 2.
     */
    modeBetaCipher(int numColumns);

    /**
     * @brief Зашифрование открытого текста.
     * @param open_text Открытый текст.
     * @return Зашифрованная строка.
     * @throw std::invalid_argument если текст пустой.
     */
    std::string encrypt(const std::string& open_text);

    /**
     * @brief Расшифрование зашифрованного текста.
     * @param cipher_text Зашифрованный текст.
     * @return Исходная строка.
     * @throw std::invalid_argument если текст пустой.
     */
    std::string decrypt(const std::string& cipher_text);
};
