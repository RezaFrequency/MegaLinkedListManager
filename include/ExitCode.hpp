// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

namespace ExitCode {
    inline constexpr int Success             = 0;
    inline constexpr int InitializationError = 1;
    inline constexpr int InputError          = 2;
    inline constexpr int OutputError         = 3;
    inline constexpr int SignalException     = 4;
    inline constexpr int MLLMException       = 7;
    inline constexpr int AllocationError     = 8;
    inline constexpr int UnknownException    = 9;
}