#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <cstddef>
#include <string>

class DateTimeValidator
{
public:
    DateTimeValidator() = delete;

    static bool isValid(const std::string& value);

private:
    static bool isDigit(char character);

    static bool areDigits(
        const std::string& value,
        std::size_t startPosition,
        std::size_t endPosition);

    static int getTwoDigitValue(
        const std::string& value,
        std::size_t position);

    static bool isInRange(
        int value,
        int minimum,
        int maximum);

    static bool hasValidSeparators(const std::string& value);

    static bool hasValidDateTimeDigits(const std::string& value);

    static bool hasValidDateTimeRanges(const std::string& value);

    static bool hasValidTimezone(const std::string& value);
};

#endif