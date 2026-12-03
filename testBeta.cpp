#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <locale>
#include <functional>
#include "modeBetaCipher.h"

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

// ==================== ТЕСТЫ КОНСТРУКТОРА (5 тестов) ====================
SUITE(ConstructorTests) {
    cout << "\n--- ТЕСТЫ КОНСТРУКТОРА (5 тестов) ---\n";
    testCounter = 0;

    TEST(ValidKey) {
        modeBetaCipher c(3);
    } TEST_END

    TEST(LargeKey) {
        modeBetaCipher c(10);
    } TEST_END

    TEST(MinValidKey) {
        modeBetaCipher c(2);
    } TEST_END

    TEST(KeyLessThanTwo) {
        CHECK_THROW(modeBetaCipher(1), invalid_argument);
    } TEST_END

    TEST(ZeroKey) {
        CHECK_THROW(modeBetaCipher(0), invalid_argument);
    } TEST_END
}

// ==================== ТЕСТЫ МЕТОДА ENCRYPT (5 тестов) ====================
SUITE(EncryptTests) {
    cout << "\n--- ТЕСТЫ ENCRYPT (5 тестов) ---\n";
    testCounter = 0;

    TEST(SimpleEncrypt) {
        modeBetaCipher c(3);
        wstring result = c.encrypt(L"ПРИВЕТ");
        CHECK(result.size() > 0);
    } TEST_END

    TEST(LongText) {
        modeBetaCipher c(3);
        wstring result = c.encrypt(L"ШИФРОВАНИЕМАРШРУТНОЙПЕРЕСТАНОВКОЙ");
        CHECK(result.size() > 0);
    } TEST_END

    TEST(TextNotMultipleOfKey) {
        modeBetaCipher c(3);
        wstring result = c.encrypt(L"ПРИВЕТМ");
        CHECK(result.size() > 0);
    } TEST_END

    TEST(EmptyText) {
        modeBetaCipher c(3);
        CHECK_THROW(c.encrypt(L""), invalid_argument);
    } TEST_END

    TEST(MaxKey) {
        modeBetaCipher c(10);
        wstring result = c.encrypt(L"ТЕСТИРОВАНИЕ");
        CHECK(result.size() > 0);
    } TEST_END
}

// ==================== ТЕСТЫ МЕТОДА DECRYPT (5 тестов) ====================
SUITE(DecryptTests) {
    cout << "\n--- ТЕСТЫ DECRYPT (5 тестов) ---\n";
    testCounter = 0;

    TEST(SimpleDecrypt) {
        modeBetaCipher c(3);
        wstring original = L"ПРИВЕТМИР";
        wstring encrypted = c.encrypt(original);
        wstring decrypted = c.decrypt(encrypted);
        CHECK(original == decrypted);
    } TEST_END

    TEST(LongTextRoundTrip) {
        modeBetaCipher c(3);
        wstring original = L"ШИФРОВАНИЕМАРШРУТНОЙПЕРЕСТАНОВКОЙ";
        wstring encrypted = c.encrypt(original);
        wstring decrypted = c.decrypt(encrypted);
        CHECK(original == decrypted);
    } TEST_END

    TEST(Key5RoundTrip) {
        modeBetaCipher c(5);
        wstring original = L"ТЕСТИРОВАНИЕШИФРА";
        wstring encrypted = c.encrypt(original);
        wstring decrypted = c.decrypt(encrypted);
        CHECK(original == decrypted);
    } TEST_END

    TEST(Key10RoundTrip) {
        modeBetaCipher c(10);
        wstring original = L"ДЛИННЫЙТЕКСТДЛЯПРОВЕРКИРАБОТЫШИФРА";
        wstring encrypted = c.encrypt(original);
        wstring decrypted = c.decrypt(encrypted);
        CHECK(original == decrypted);
    } TEST_END

    TEST(EmptyTextDecrypt) {
        modeBetaCipher c(3);
        CHECK_THROW(c.decrypt(L""), invalid_argument);
    } TEST_END
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "=== ПОЛНОЕ ТЕСТИРОВАНИЕ ШИФРА МАРШРУТНОЙ ПЕРЕСТАНОВКИ (15 тестов) ===\n";

    // Тесты запускаются автоматически через статические конструкторы SUITE

    cout << "\n=== ИТОГОВЫЕ РЕЗУЛЬТАТЫ ===\n";
    cout << "Всего тестов: 15\n";
    cout << "Пройдено успешно: " << globalResult.passed << "\n";
    cout << "Не пройдено: " << globalResult.failed << "\n";

    int totalExpected = 15;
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
