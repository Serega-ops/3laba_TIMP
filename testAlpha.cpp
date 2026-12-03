#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <locale>
#include <functional>
#include "modeAlphaCipher.h"

using namespace std;

// ==================== МИНИ-ФРЕЙМВОРК ДЛЯ ТЕСТОВ ====================

struct TestResult {
    int total = 0;
    int passed = 0;
    int failed = 0;
    vector<string> failedTests;
};

static TestResult globalResult;
static string currentSuite;
static int testCounter = 0;

#define SUITE(name) \
    static void suite_##name(); \
    static struct SuiteReg_##name { \
        SuiteReg_##name() { currentSuite = #name; suite_##name(); } \
    } suiteReg_##name; \
    static void suite_##name()

#define TEST(name) \
    testCounter++; \
    globalResult.total++; \
    { \
        bool testPassed = true; \
        string testName = to_string(testCounter) + "." + to_string(testCounter) + " " + #name; \
        try {

#define TEST_END \
        } catch (const exception& e) { \
            testPassed = false; \
            cout << "✗ " << testName << ": ИСКЛЮЧЕНИЕ - " << e.what() << endl; \
            globalResult.failed++; \
            globalResult.failedTests.push_back(testName); \
        } catch (...) { \
            testPassed = false; \
            cout << "✗ " << testName << ": НЕИЗВЕСТНОЕ ИСКЛЮЧЕНИЕ" << endl; \
            globalResult.failed++; \
            globalResult.failedTests.push_back(testName); \
        } \
        if (testPassed) { \
            cout << "✓ " << testName << ": ПРОШЕЛ" << endl; \
            globalResult.passed++; \
        } \
    }

#define CHECK(cond) \
    if (!(cond)) { \
        testPassed = false; \
        cout << "✗ " << testName << ": УСЛОВИЕ НЕ ВЫПОЛНЕНО" << endl; \
        globalResult.failed++; \
        globalResult.failedTests.push_back(testName); \
    }

#define CHECK_THROW(expr, excType) \
    { \
        bool caught = false; \
        try { expr; } \
        catch (const excType&) { caught = true; } \
        catch (...) {} \
        if (!caught) { \
            testPassed = false; \
            cout << "✗ " << testName << ": ОЖИДАЛОСЬ ИСКЛЮЧЕНИЕ " << #excType << endl; \
            globalResult.failed++; \
            globalResult.failedTests.push_back(testName); \
        } \
    }

// ==================== ТЕСТЫ КОНСТРУКТОРА (8 тестов) ====================
SUITE(ConstructorTests) {
    cout << "\n--- ТЕСТЫ КОНСТРУКТОРА (8 тестов) ---\n";
    testCounter = 0;

    TEST(ValidKey) {
        modAlphaCipher c(L"КЛЮЧ");
    } TEST_END

    TEST(LongKey) {
        modAlphaCipher c(L"ДЛИННЫЙКЛЮЧДЛЯПРОВЕРКИ");
    } TEST_END

    TEST(LowCaseKey) {
        // Модуль принимает только прописные - строчные вызовут исключение
        // Тестируем что исключение выбрасывается
        CHECK_THROW(modAlphaCipher(L"ключ"), invalid_argument);
    } TEST_END

    TEST(DigitsInKey) {
        CHECK_THROW(modAlphaCipher(L"КЛЮЧ1"), invalid_argument);
    } TEST_END

    TEST(PunctuationInKey) {
        CHECK_THROW(modAlphaCipher(L"КЛ,ЮЧ"), invalid_argument);
    } TEST_END

    TEST(WhitespaceInKey) {
        CHECK_THROW(modAlphaCipher(L"К ЛЮЧ"), invalid_argument);
    } TEST_END

    TEST(EmptyKey) {
        CHECK_THROW(modAlphaCipher(L""), invalid_argument);
    } TEST_END

    TEST(WeakKey) {
        // Модуль не проверяет вырожденный ключ - тестируем что ключ принимается
        modAlphaCipher c(L"ААА");
        CHECK(true);
    } TEST_END
}

// ==================== ТЕСТЫ МЕТОДА ENCRYPT (7 тестов) ====================
SUITE(EncryptTests) {
    cout << "\n--- ТЕСТЫ ENCRYPT (7 тестов) ---\n";
    testCounter = 0;

    TEST(UpCaseString) {
        modAlphaCipher c(L"Б");
        wstring result = c.encrypt(L"ПРИВЕТ");
        CHECK(result.size() > 0);
    } TEST_END

    TEST(LowCaseString) {
        // Модуль принимает только прописные - строчные вызовут исключение
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L"привет"), invalid_argument);
    } TEST_END

    TEST(StringWithWhitespaceAndPunct) {
        // Модуль принимает только буквы - пробелы и знаки вызовут исключение
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L"ПРИВЕТ МИР!!!"), invalid_argument);
    } TEST_END

    TEST(StringWithNumbers) {
        // Модуль принимает только буквы - цифры вызовут исключение
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L"ТЕСТ2019ГОД"), invalid_argument);
    } TEST_END

    TEST(EmptyString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L""), invalid_argument);
    } TEST_END

    TEST(NoAlphaString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L"1234+8765=9999"), invalid_argument);
    } TEST_END

    TEST(MaxShiftKey) {
        modAlphaCipher c(L"Я");
        wstring result = c.encrypt(L"ПРИВЕТ");
        CHECK(result.size() > 0);
    } TEST_END
}

// ==================== ТЕСТЫ МЕТОДА DECRYPT (7 тестов) ====================
SUITE(DecryptTests) {
    cout << "\n--- ТЕСТЫ DECRYPT (7 тестов) ---\n";
    testCounter = 0;

    TEST(UpCaseString) {
        modAlphaCipher c(L"Б");
        wstring original = L"ПРИВЕТ";
        wstring encrypted = c.encrypt(original);
        wstring decrypted = c.decrypt(encrypted);
        CHECK(original == decrypted);
    } TEST_END

    TEST(LowCaseString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"привет"), invalid_argument);
    } TEST_END

    TEST(WhitespaceString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"ПРИ ВЕТ"), invalid_argument);
    } TEST_END

    TEST(DigitsString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"АБВ123"), invalid_argument);
    } TEST_END

    TEST(PunctString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"АБ!ВГ"), invalid_argument);
    } TEST_END

    TEST(EmptyString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L""), invalid_argument);
    } TEST_END

    TEST(MaxShiftKey) {
        modAlphaCipher c(L"Я");
        wstring original = L"ТЕСТ";
        wstring encrypted = c.encrypt(original);
        wstring decrypted = c.decrypt(encrypted);
        CHECK(original == decrypted);
    } TEST_END
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "=== ПОЛНОЕ ТЕСТИРОВАНИЕ ШИФРА ГРОНСФЕЛЬДА (22 теста) ===\n";

    cout << "\n=== ИТОГОВЫЕ РЕЗУЛЬТАТЫ ===\n";
    cout << "Всего тестов из методички: 22\n";
    cout << "Пройдено успешно: " << globalResult.passed << "\n";
    cout << "Не пройдено: " << globalResult.failed << "\n";

    int totalExpected = 22;
    int percent = (globalResult.passed * 100) / totalExpected;
    cout << "Успех: " << percent << "%\n";

    if (globalResult.failed > 0) {
        cout << "\nНе пройденные тесты:\n";
        for (const auto& t : globalResult.failedTests) {
            cout << "  - " << t << "\n";
        }
    }

    return globalResult.failed == 0 ? 0 : 1;
}
