#include "Validator.h"

bool DateTimeValidator::isValid(const std::string& value)
{
    /*
     * Supported formats:
     *
     * YYYY-MM-DDThh:mm:ssZ
     * YYYY-MM-DDThh:mm:ss+hh:mm
     * YYYY-MM-DDThh:mm:ss-hh:mm
     */
    if (value.length() != 20U && value.length() != 25U)
    {
        return false;
    }

    if (!hasValidSeparators(value))
    {
        return false;
    }

    if (!hasValidDateTimeDigits(value))
    {
        return false;
    }

    if (!hasValidDateTimeRanges(value))
    {
        return false;
    }

    return hasValidTimezone(value);
}

bool DateTimeValidator::isDigit(char character)
{
    return character >= '0' && character <= '9';
}

bool DateTimeValidator::areDigits(
    const std::string& value,
    std::size_t startPosition,
    std::size_t endPosition)
{
    for (std::size_t index = startPosition;
         index <= endPosition;
         ++index)
    {
        if (!isDigit(value[index]))
        {
            return false;
        }
    }

    return true;
}

int DateTimeValidator::getTwoDigitValue(
    const std::string& value,
    std::size_t position)
{
    return ((value[position] - '0') * 10) +
           (value[position + 1U] - '0');
}

bool DateTimeValidator::isInRange(
    int value,
    int minimum,
    int maximum)
{
    return value >= minimum && value <= maximum;
}

bool DateTimeValidator::hasValidSeparators(
    const std::string& value)
{
    return value[4] == '-' &&
           value[7] == '-' &&
           value[10] == 'T' &&
           value[13] == ':' &&
           value[16] == ':';
}

bool DateTimeValidator::hasValidDateTimeDigits(
    const std::string& value)
{
    return areDigits(value, 0U, 3U) &&
           areDigits(value, 5U, 6U) &&
           areDigits(value, 8U, 9U) &&
           areDigits(value, 11U, 12U) &&
           areDigits(value, 14U, 15U) &&
           areDigits(value, 17U, 18U);
}

bool DateTimeValidator::hasValidDateTimeRanges(
    const std::string& value)
{
    const int month = getTwoDigitValue(value, 5U);
    const int day = getTwoDigitValue(value, 8U);
    const int hour = getTwoDigitValue(value, 11U);
    const int minute = getTwoDigitValue(value, 14U);
    const int second = getTwoDigitValue(value, 17U);

    // Calendar validation is intentionally skipped as specified by the problem.
    // For example, February 31 is considered valid.
    return isInRange(month, 1, 12) &&
           isInRange(day, 1, 31) &&
           isInRange(hour, 0, 23) &&
           isInRange(minute, 0, 59) &&
           isInRange(second, 0, 59);
}

bool DateTimeValidator::hasValidTimezone(
    const std::string& value)
{
    if (value.length() == 20U)
    {
        return value[19] == 'Z';
    }

    if (value[19] != '+' && value[19] != '-')
    {
        return false;
    }

    if (value[22] != ':')
    {
        return false;
    }

    if (!areDigits(value, 20U, 21U) ||
        !areDigits(value, 23U, 24U))
    {
        return false;
    }

    const int timezoneHour =
        getTwoDigitValue(value, 20U);

    const int timezoneMinute =
        getTwoDigitValue(value, 23U);

    // Validate timezone using a 24-hour clock and 60-minute range.
    return isInRange(timezoneHour, 0, 23) &&
           isInRange(timezoneMinute, 0, 59);
}