// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
#endif

#include "../include/Signal.hpp"

#ifndef _WIN32
    #include <csignal>
#else
    #include <atomic>
    #include <windows.h>
#endif

namespace {
    #ifndef _WIN32
        volatile std::sig_atomic_t signalDelivered = 0;

        // Records a signal for the main thread to handle.
        extern "C" void signalHandler(int) noexcept {
            signalDelivered = 1;
        }

    #else
        std::atomic<bool> controlEventDelivered = false;

        // Records console control events.
        BOOL WINAPI consoleEventHandler(DWORD type) noexcept {
            switch (type) {
                case CTRL_C_EVENT:
                case CTRL_BREAK_EVENT:
                    controlEventDelivered.store(true, std::memory_order_relaxed);
                    return TRUE;
                default:
                    return FALSE;
            }
        }

    #endif
}

bool Signal::delivered() noexcept {
    #ifndef _WIN32
        return signalDelivered != 0;
    #else
        return controlEventDelivered.load(std::memory_order_relaxed);
    #endif
}

bool Signal::install() noexcept {
    #ifndef _WIN32
        struct sigaction action = {};
        action.sa_handler = signalHandler;
        if (sigemptyset(&action.sa_mask) == -1) return false;
        constexpr int sigs[] = {SIGINT, SIGTERM, SIGHUP, SIGQUIT, SIGPIPE};
        for (int sig : sigs) if (sigaction(sig, &action, nullptr) == -1) return false;
        return true;
    #else
        return SetConsoleCtrlHandler(consoleEventHandler, TRUE) != 0;
    #endif
}