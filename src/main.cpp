// src/main.cpp
#include <ql/quantlib.hpp> // Include QuantLib header
#include <iostream>

// 声明函数，告知编译器该函数存在于其他地方
int test_analytic_vanilla();
int testChinaCalendar();

int main() {
    std::cout << "Main function starting..." << std::endl;

    // 调用 analytic_vanilla.cpp 中的函数
    int result = test_analytic_vanilla();

    // 调用 CN_daycounter_test.cpp 中的函数
    // int result = testChinaCalendar();

    std::cout << "Back in main, test result code: " << result << std::endl;
    std::cout << "Main function ending..." << std::endl;

    return 0;
}