// File: src/CN_daycounter_test.cpp
#include <ql/quantlib.hpp>
#include <iostream>

using namespace QuantLib;

int testChinaCalendar() {
    Calendar calendar = China();
    
    Date startDate(1, February, 2026);
    Date endDate(27, February, 2026);
    
    std::cout << "Testing Period: " << startDate << " To " << endDate << std::endl;
    
    // Calculate business day count
    Size businessDays = calendar.businessDaysBetween(startDate, endDate);
    std::cout << "Business Days Count (QuantLib): " << businessDays << std::endl;
    
    // List all non-business days
    std::cout << "\nNon-Business Days List:" << std::endl;
    for (Date date = startDate; date <= endDate; ++date) {
        if (!calendar.isBusinessDay(date)) {
            std::cout << date << " (" << date.weekday() << ")" << std::endl;
        }
    }
    
    // List all business days
    std::cout << "\nBusiness Days List:" << std::endl;
    int count = 0;
    for (Date date = startDate; date <= endDate; ++date) {
        if (calendar.isBusinessDay(date)) {
            std::cout << date << " (" << date.weekday() << ")" << std::endl;
            count++;
        }
    }
    std::cout << "Business Days Count (Manual): " << count << std::endl;
    
    return 0;
}