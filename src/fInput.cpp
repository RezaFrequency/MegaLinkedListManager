// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/fInput.hpp"

#include "../include/Exception.hpp"
#include "../include/Signal.hpp"

#include <cctype>
#include <charconv>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <system_error>

namespace {
    // Shared input buffer, reusing allocated capacity between input operations.
    std::string inputBuffer;
}

void fInput::getline(std::string& s) {
    if (Signal::delivered()) throw signal_exception();
    if (std::cout.fail()) throw output_error();
    if (!std::getline(std::cin, s)) {
        if (Signal::delivered()) throw signal_exception();
        throw input_error();
    }
}

bool fInput::getline(std::istream& is, std::string& s) {
    if (!std::getline(is, s)) {
        if (is.eof()) return false;
        throw input_error();
    }
    return true;
}

bool fInput::isNumber(std::string_view s, double& result) noexcept {
    if (s.empty()) return false; /* Rejecting empty input */
    const auto isDigit = [](char c) noexcept { return (c >= '0' && c <= '9'); };
    std::string_view::size_type i = 0;
    const bool hasLeadingPlus = (s[i] == '+'); /* To accept leading plus sign */
    if (((hasLeadingPlus || s[i] == '-') ? ++i : i) == s.size()) return false; /* Accepting signs + Rejecting solo signs */
    bool significandIsZero = true; /* To reject nonzero underflows */
    // Validating the integer part of the significand
    if (s[i] != '.') {
        if (!isDigit(s[i])) return false; /* Rejection if the first character of the integer part isn't a digit */
        for (; i < s.size() && isDigit(s[i]); ++i) if (s[i] != '0') significandIsZero = false; /* Advancing i to end of the integer part */
    }
    // Validating the decimal point and the fractional part of the significand
    if (i < s.size() && s[i] == '.') {
        if (++i == s.size() || !isDigit(s[i])) return false; /* Rejecting trailing decimal point or a non-digit after it */
        for (; i < s.size() && isDigit(s[i]); ++i) if (s[i] != '0') significandIsZero = false; /* Advancing i past fractional digits */
    }
    // Validating the optional exponent
    if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
        if (++i < s.size() && (s[i] == '+' || s[i] == '-')) ++i; /* Accepting exponent signs */
        if (i == s.size() || !isDigit(s[i])) return false; /* Rejection trailing exponent symbol or sign, or a non-digit after either one */
        for (; i < s.size() && isDigit(s[i]); ++i); /* Advancing i past exponent digits */
    }
    if (i != s.size()) return false; /* Rejecting extra characters */
    // Input conversion + Remaining validations
    if (double value; std::from_chars(s.data() + (hasLeadingPlus ? 1 : 0), s.data() + s.size(), value).ec == std::errc{} /* Rejecting overflow and underflow */
    && (value != 0 || significandIsZero)) { /* Rejecting nonzero underflows */
        // Assigning the result after validations
        result = value;
        return true;
    }
    return false;
}

template <std::unsigned_integral T>
bool fInput::isUnsigned(std::string_view s, T& result) noexcept {
    if (s.empty() || (s.size() > 1 && s[0] == '0')) return false;
    T value = 0;
    for (std::string_view::size_type i = 0; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
        const T digit = static_cast<T>(s[i] - '0');
        if (value > (std::numeric_limits<T>::max() - digit) / 10) return false;
        value = value * 10 + digit;
    }
    result = value;
    return true;
}
template bool fInput::isUnsigned<unsigned int>(std::string_view, unsigned int&) noexcept;
template bool fInput::isUnsigned<std::size_t>(std::string_view, std::size_t&) noexcept;

bool fInput::cleanString(std::string& s) {
    if (s.empty()) return false; /* Rejecting empty input */
    const std::string::size_type n = s.size();
    std::string::size_type first = 0;
    for (; first < n && std::isspace(static_cast<unsigned char>(s[first])); ++first); /* Skipping leading whitespace */
    if (first == n) return false; /* Rejecting all-whitespace input */
    // Validating remaining characters
    for (std::string::size_type i = first; i < n; ++i)
        if (const unsigned char c = static_cast<unsigned char>(s[i]); !std::isspace(c) && !std::isprint(c)) return false; /* Rejecting non-printable characters */
    // In-place sanitization
    std::string::size_type write = 0;
    bool inWhitespace = false;
    for (std::string::size_type read = first; read < n; ++read) {
        if (const unsigned char c = static_cast<unsigned char>(s[read]); !std::isspace(c)) {
            if (inWhitespace) s[write++] = ' '; /* Collapsing whitespace */
            inWhitespace = false;
            s[write++] = static_cast<char>(c);
        } else inWhitespace = true;
    }
    s.resize(write); /* Removing trailing whitespace */
    return true;
}

std::string fInput::getCleanName(std::string_view prompt) {
    if (!prompt.empty()) std::cout << prompt;
    while (true) {
        getline(inputBuffer);
        if (!cleanString(inputBuffer))
            std::cout << "Invalid input. Enter another name:\n";
        else {
            if (inputBuffer.find(',') == std::string::npos) return inputBuffer;
            std::cout << "List name can't contain comma. Enter another name:\n";
        }
    }
}

char fInput::getYesNo(std::string_view prompt) {
    if (!prompt.empty()) std::cout << prompt;
    while (true) {
        getline(inputBuffer);
        if (inputBuffer.size() == 1) {
            const char c = inputBuffer.front();
            if (c == 'y' || c == 'Y') return 'y';
            if (c == 'n' || c == 'N') return 'n';
        }
        std::cout << "Invalid input. Enter y or n:\n";
    }
}

double fInput::getValue(std::string_view prompt) {
    if (!prompt.empty()) std::cout << prompt;
    double number;
    while (true) {
        getline(inputBuffer);
        if (isNumber(inputBuffer, number)) return number;
        std::cout << "Invalid input. Enter a valid number:\n";
    }
}

template <std::unsigned_integral T>
T fInput::getUnsigned(T min, std::string_view prompt, T max, bool allowZero) {
    if (!prompt.empty()) std::cout << prompt;
    T number;
    while (true) {
        getline(inputBuffer);
        if (isUnsigned(inputBuffer, number) && number <= max && (number >= min || (allowZero && number == 0))) return number;
        std::cout << "Invalid input. Enter a valid positive integer" << ((min == 0 || allowZero) ? " or 0:\n" : ":\n");
    }
}
template unsigned int fInput::getUnsigned<unsigned int>(unsigned int, std::string_view, unsigned int, bool);
template std::size_t fInput::getUnsigned<std::size_t>(std::size_t, std::string_view, std::size_t, bool);