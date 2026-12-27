// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/ValueFormat.hpp"

#include <charconv>
#include <system_error>

std::string_view ValueFormat::shortestRoundTrip(double value, std::string& buffer) {
    if (buffer.size() < buffer.capacity()) buffer.resize(buffer.capacity());
    else if (buffer.empty()) buffer.resize(1);
    while (true) {
        const auto [ptr, ec] = std::to_chars(buffer.data(), buffer.data() + buffer.size(), value);
        if (ec == std::errc{}) return {buffer.data(), static_cast<std::string::size_type>(ptr - buffer.data())};
        buffer.resize(buffer.size() * 2);
    }
}