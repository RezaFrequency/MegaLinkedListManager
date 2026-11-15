// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

// Handles POSIX signals and Windows console control events.
namespace Signal {

    // Returns whether a signal or console control event has been delivered.
    bool delivered() noexcept;

    // Installs platform-specific handlers. Returns success status.
    bool install() noexcept;

}