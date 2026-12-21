// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <concepts>
#include <cstddef>
#include <iosfwd>
#include <limits>
#include <string>
#include <string_view>

// Manages input acquisition, safety, validation, and sanitization.
namespace fInput {

    // Reads console input with failure and signal management.
    void getline(std::string& s);

    // Reads one line of save file content with failure management.
    // Returns false at EOF.
    bool getline(std::istream& is, std::string& s);

    // Validates 's' (decimal or scientific notation) and parses it into 'result'.
    // Accepts finite normal and subnormal values, including signed zero.
    // For significand, accepts an optional sign and either an integer with an optional fractional part, or a leading decimal point followed by fractional digits.
    // Rejects whitespace, malformed syntax, non-finite spellings, overflow, and nonzero inputs that underflow to zero.
    // Failure-atomic; 'result' is changed only if 's' is valid.
    bool isNumber(std::string_view s, double& result) noexcept;

    // Validates 's' (only unsigned integer) and parses it into 'result'.
    // Failure-atomic; 'result' is changed only if 's' is a valid unsigned integer.
    // Returns false if 's' is malformed or out-of-range.
    template <std::unsigned_integral T>
    bool isUnsigned(std::string_view s, T& result) noexcept;
    extern template bool isUnsigned<unsigned int>(std::string_view, unsigned int&) noexcept;
    extern template bool isUnsigned<std::size_t>(std::string_view, std::size_t&) noexcept;

    // Validates and sanitizes 's' in place by removing leading/trailing whitespace and collapsing internal whitespace.
    // Failure-atomic; 's' is changed only if characters are printable or whitespace, and cleaning doesn't make it empty. Returns false otherwise.
    bool cleanString(std::string& s);

    // Gets a cleaned name. Rejects names containing commas.
    std::string getCleanName(std::string_view prompt = "");

    // Gets uppercase or lowercase y and n and returns the lowercase equivalent.
    char getYesNo(std::string_view prompt = "");

    // Gets a value.
    double getValue(std::string_view prompt = "");

    // Gets an unsigned integer within [min, max] and optionally 0 if 'allowZero' is true.
    template <std::unsigned_integral T>
    T getUnsigned(T min = 0, std::string_view prompt = "", T max = std::numeric_limits<T>::max(), bool allowZero = false);
    extern template unsigned int getUnsigned<unsigned int>(unsigned int, std::string_view, unsigned int, bool);
    extern template std::size_t getUnsigned<std::size_t>(std::size_t, std::string_view, std::size_t, bool);

}