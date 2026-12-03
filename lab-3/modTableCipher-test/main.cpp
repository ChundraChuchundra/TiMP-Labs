#include <UnitTest++/UnitTest++.h>
#include <locale>

int main(int argc, char** argv) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    return UnitTest::RunAllTests();
}
