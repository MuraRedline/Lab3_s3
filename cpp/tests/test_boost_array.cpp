#include <boost/test/unit_test.hpp>
#include "array.h"
#include <sstream>

BOOST_AUTO_TEST_CASE(array_operations) {
    SimpleArray array(3);

    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());

    array.printArray();          // Массив пуст.
    array.add("b");              // b
    array.add("c");              // b c
    array.addAtIndex("0", "a");  // a b c
    array.printArray();

    array.add("extra");          // Массив заполнен.
    array.addAtIndex("1", "x");  // Массив заполнен и для вставки по индексу.
    array.addAtIndex("9", "x");  // Индекс вне диапазона.
    array.getLength();           // Размер по-прежнему 3.

    array.getItem("1");          // На индексе 1 находится b.
    array.replaceItem("1", "B"); // a B c
    array.removeAtIndex("0");    // B c
    array.printArray();
    array.getLength();           // Размер стал 2.

    array.getItem("9");
    array.replaceItem("9", "x");
    array.removeAtIndex("9");

    cout.rdbuf(oldBuffer);

    const string expected =
        "Массив пуст!\n"
        "Добавлено: b\n"
        "Добавлено: c\n"
        "Добавлено a на индекс 0\n"
        "Массив: a b c \n"
        "Ошибка: Массив заполнен!\n"
        "Ошибка: Массив заполнен!\n"
        "Ошибка: Индекс вне диапазона!\n"
        "Текущий размер массива: 3\n"
        "Элемент на индексе 1: b\n"
        "Элемент на индексе 1 заменён на B\n"
        "Удалён элемент на индексе: 0\n"
        "Массив: B c \n"
        "Текущий размер массива: 2\n"
        "Ошибка: Индекс вне диапазона!\n"
        "Ошибка: Индекс вне диапазона!\n"
        "Ошибка: Индекс вне диапазона!\n";

    BOOST_TEST(output.str() == expected);
}