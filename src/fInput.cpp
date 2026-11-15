// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/fInput.hpp"

#include "../include/Exception.hpp"
#include "../include/Signal.hpp"

#include <cctype>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>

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
    if (s.empty()) return false;
    std::string_view::size_type i = (s[0] == '+' || s[0] == '-') ? 1 : 0;
    if (i == s.size() || s.back() == '.' || s[i] == '.') return false;
    if (s[i] == '0' && s.size() - i > 1 && s[i+1] != '.') return false;
    double whole = 0, frac = 0, factor = 0.1;
    bool dotSeen = false;
    for (; i < s.size(); ++i) {
        if (isdigit(static_cast<unsigned char>(s[i]))) {
            const unsigned int digit = static_cast<unsigned int>(s[i] - '0');
            if (!dotSeen) {
                if (whole > std::numeric_limits<double>::max() / 10) return false;
                whole = whole * 10 + digit;
            } else {
                if (factor < std::numeric_limits<double>::min() * 10) continue;
                frac += digit * factor;
                factor *= 0.1;
            }
        } else if (s[i] == '.') {
            if (dotSeen) return false;
            dotSeen = true;
        } else return false;
    }
    whole = (s[0] != '-') ? whole + frac : -(whole + frac);
    if (!std::isfinite(whole)) return false;
    result = whole;
    return true;
}

template <std::unsigned_integral T>
bool fInput::isUnsigned(std::string_view s, T& result) noexcept {
    if (s.empty() || (s.size() > 1 && s[0] == '0')) return false;
    T temp = 0;
    for (std::string_view::size_type i = 0; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
        const T digit = static_cast<T>(s[i] - '0');
        if (temp > (std::numeric_limits<T>::max() - digit) / 10) return false;
        temp = temp * 10 + digit;
    }
    result = temp;
    return true;
}

template bool fInput::isUnsigned<unsigned int>(std::string_view, unsigned int&) noexcept;
template bool fInput::isUnsigned<std::size_t>(std::string_view, std::size_t&) noexcept;

bool fInput::cleanString(std::string& s) {
    if (s.empty()) return false;
    const std::string::size_type n = s.size();
    std::string::size_type first = 0;
    while (first < n && std::isspace(static_cast<unsigned char>(s[first]))) ++first;
    if (first == n) return false;
    for (std::string::size_type i = first; i < n; ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (!std::isspace(c) && !std::isprint(c)) return false;
    }
    std::string::size_type write = 0;
    bool inWhitespace = false;
    for (std::string::size_type read = first; read < n; ++read) {
        unsigned char c = static_cast<unsigned char>(s[read]);
        if (!std::isspace(c)) {
            if (inWhitespace) s[write++] = ' ';
            inWhitespace = false;
            s[write++] = static_cast<char>(c);
        } else inWhitespace = true;
    }
    s.resize(write);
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
        if (inputBuffer == "y" || inputBuffer == "n") return inputBuffer.front();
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
T fInput::getUnsigned(T min, std::string_view prompt, T max) {
    if (!prompt.empty()) std::cout << prompt;
    T number;
    while (true) {
        getline(inputBuffer);
        if (isUnsigned(inputBuffer, number) && number >= min && number <= max) return number;
        std::cout << "Invalid input. Enter a valid positive integer" << ((min == 0) ? " or 0:\n" : ":\n");
    }
}

template unsigned int fInput::getUnsigned<unsigned int>(unsigned int, std::string_view, unsigned int);
template std::size_t fInput::getUnsigned<std::size_t>(std::size_t, std::string_view, std::size_t);