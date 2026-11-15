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

    // Reads user input with failure and signal management.
    void getline(std::string& s);

    // Reads one line of save file content with failure management.
    // Returns false at EOF.
    bool getline(std::istream& is, std::string& s);

    // Validates 's' (integer or floating-point) and parses it into 'result'.
    // Failure-atomic; 'result' is changed only if 's' is a valid number.
    // Returns false if 's' is malformed, out-of-range, or non-finite.
    bool isNumber(std::string_view s, double& result) noexcept;

    // Validates 's' (only unsigned integer) and parses it into 'result'.
    // Failure-atomic; 'result' is changed only if 's' is a valid unsigned integer.
    // Returns false if 's' is malformed or out-of-range.
    template <std::unsigned_integral T>
    bool isUnsigned(std::string_view s, T& result) noexcept;

    extern template bool isUnsigned<unsigned int>(std::string_view, unsigned int&) noexcept;
    extern template bool isUnsigned<std::size_t>(std::string_view, std::size_t&) noexcept;

    // Validates and sanitizes 's' in place by removing leading/trailing whitespace and collapsing internal whitespace.
    // Failure-atomic; 's' is changed only if characters are printable and cleaning doesn't make it empty. Returns false otherwise.
    bool cleanString(std::string& s);

    // Gets a cleaned name from the user.
    // Rejects names containing commas.
    std::string getCleanName(std::string_view prompt = "");

    // Gets y or n from the user.
    char getYesNo(std::string_view prompt = "");

    // Gets a value from the user.
    double getValue(std::string_view prompt = "");

    // Gets an unsigned integer within [min, max] from the user.
    template <std::unsigned_integral T>
    T getUnsigned(T min, std::string_view prompt = "", T max = std::numeric_limits<T>::max());

    extern template unsigned int getUnsigned<unsigned int>(unsigned int, std::string_view, unsigned int);
    extern template std::size_t getUnsigned<std::size_t>(std::size_t, std::string_view, std::size_t);

}