#include <gtest/gtest.h>
#include "charSet.h"
#include "intSet.h"
#include <set>
#include <unordered_set>
#include <ctime>

// Тесты для CharSet

TEST(CharSetTests, BasicOperations) {
    CharSet s;
    s.insert('a');
    s.insert('b');

    EXPECT_TRUE(s.isContain('a'));
    EXPECT_TRUE(s.isContain('b'));
    EXPECT_FALSE(s.isContain('c'));

    s.erase('a');
    EXPECT_FALSE(s.isContain('a'));
    EXPECT_TRUE(s.isContain('b'));
}

TEST(CharSetTests, MathOperations) {
    CharSet A, B;
    A.insert('a'); A.insert('b'); A.insert('c');
    B.insert('b'); B.insert('c'); B.insert('d');

    CharSet Union = A + B;
    EXPECT_TRUE(Union.isContain('a'));
    EXPECT_TRUE(Union.isContain('d'));

    CharSet Intersect = A * B;
    EXPECT_FALSE(Intersect.isContain('a'));
    EXPECT_TRUE(Intersect.isContain('b'));
    EXPECT_FALSE(Intersect.isContain('d'));

    CharSet Diff = A - B;
    EXPECT_TRUE(Diff.isContain('a'));
    EXPECT_FALSE(Diff.isContain('b'));
}

// Тесты для IntSet

TEST(IntSetTests, BasicOperationsAndBoundaries) {
    IntSet s(100, 200);
    s.insert(150);
    s.insert(200);

    EXPECT_TRUE(s.isContain(150));
    EXPECT_TRUE(s.isContain(200));
    EXPECT_FALSE(s.isContain(100)); // Не добавляли
    
    // Проверка выхода за границы (не должно упасть)
    s.insert(50);
    s.insert(300);
    EXPECT_FALSE(s.isContain(50));
    EXPECT_FALSE(s.isContain(300));
}

TEST(IntSetTests, MathOperationsDifferentRanges) {
    IntSet A(10, 30);
    A.insert(15); A.insert(20); A.insert(25);

    IntSet B(20, 50);
    B.insert(20); B.insert(25); B.insert(40);

    IntSet Union = A + B;
    EXPECT_TRUE(Union.isContain(15));
    EXPECT_TRUE(Union.isContain(40));

    IntSet Intersect = A * B;
    EXPECT_TRUE(Intersect.isContain(20));
    EXPECT_FALSE(Intersect.isContain(15));
    EXPECT_FALSE(Intersect.isContain(40));
}

// Замеры производительности

TEST(PerformanceTests, InsertAndEraseComparison) {
    int L = 0;
    int R = 5000000;

    // 1. Тест нашего IntSet
    auto start = clock();
    IntSet mySet(L, R);
    for (int i = L; i <= R; i++) mySet.insert(i);
    auto finish = clock();
    double mySetInsertTime = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = L; i <= R; i++) mySet.erase(i);
    finish = clock();
    double mySetEraseTime = (double)(finish - start) / CLOCKS_PER_SEC;

    // 2. Тест std::set
    start = clock();
    std::set<int> stlSet;
    for (int i = L; i <= R; i++) stlSet.insert(i);
    finish = clock();
    double stlSetInsertTime = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = L; i <= R; i++) stlSet.erase(i);
    finish = clock();
    double stlSetEraseTime = (double)(finish - start) / CLOCKS_PER_SEC;

    // 3. Тест std::unordered_set
    start = clock();
    std::unordered_set<int> stlUSet;
    for (int i = L; i <= R; i++) stlUSet.insert(i);
    finish = clock();
    double stlUSetInsertTime = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = L; i <= R; i++) stlUSet.erase(i);
    finish = clock();
    double stlUSetEraseTime = (double)(finish - start) / CLOCKS_PER_SEC;


    // Вывод результатов в консоль GTest
    std::cout << "\n[ PERFORMANCE RESULTS ]\n";
    std::cout << "Elements: 5,000,000\n";
    std::cout << "----------------------------------------\n";
    std::cout << "IntSet        Insert: " << mySetInsertTime << "s, Erase: " << mySetEraseTime << "s\n";
    std::cout << "std::set      Insert: " << stlSetInsertTime << "s, Erase: " << stlSetEraseTime << "s\n";
    std::cout << "unordered_set Insert: " << stlUSetInsertTime << "s, Erase: " << stlUSetEraseTime << "s\n";;
    std::cout << "----------------------------------------";
    std::cout << "\n[ SPEEDUP RATIO ]\n";
    std::cout << "Insert vs std::set:           " << (stlSetInsertTime / mySetInsertTime) << "x faster\n";
    std::cout << "Insert vs std::unordered_set: " << (stlUSetInsertTime / mySetInsertTime) << "x faster\n";
    std::cout << "Erase vs std::set:            " << (stlSetEraseTime / mySetEraseTime) << "x faster\n";
    std::cout << "Erase vs std::unordered_set:  " << (stlUSetEraseTime / mySetEraseTime) << "x faster\n";
    std::cout << "----------------------------------------\n";


    // Проверяем, что наш класс хотя бы в 5 раз быстрее красно-черного дерева (std::set)
    EXPECT_LT(mySetInsertTime * 5.0, stlSetInsertTime) << "IntSet is not fast enough compared to std::set!";
}
