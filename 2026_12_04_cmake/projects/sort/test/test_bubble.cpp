#include <gtest/gtest.h>
#include "bubble_sort.hpp"

TEST(ManyElements, ArraysEqual) {
    int actual[] = {1, 8, 2, 5, 3, 11}; //массив который меняет функция
    const int size = sizeof(actual) / sizeof(actual[0]);
    const int expected[] = {1, 2, 3, 5, 8, 11}; // заранее известный правильный ответ

    biv::bubble_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Ошибка в элементе с индексом " << i;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}