// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <string>
#include <string_view>

namespace ValueFormat {

    // Returns the shortest decimal representation that round-trips to 'value'.
    // Uses 'buffer' as writable storage, growing it when more space is needed.
    // The returned view refers to 'buffer' and is invalidated when 'buffer' is changed or destroyed.
    std::string_view shortestRoundTrip(double value, std::string& buffer);

}