/*
*   Mega Linked List Manager (MLLM) - Comprehensive Linked List Management Application by M. Reza Saberi J.
*   Copyright (C) 2026 M. Reza Saberi J.
*
*   This program is free software: you can redistribute it and/or modify
*   it under the terms of the GNU General Public License version 3, as
*   published by the Free Software Foundation.
*
*   This program is distributed in the hope that it will be useful,
*   but WITHOUT ANY WARRANTY; without even the implied warranty of
*   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*   GNU General Public License for more details.
*
*   You should have received a copy of the GNU General Public License
*   along with this program. If not, see <https://www.gnu.org/licenses/gpl-3.0.html>.
*/

/*
*   == README ==
*   This is Mega Linked List Manager (MLLM), a comprehensive linked list management application.
*   It demonstrates the implementation of a custom linked list data structure with deliberate design choices.
*   MLLM provides the ability to create linked lists and perform various operations on them.
*   It also utilizes a modular architecture to separate responsibilities.
*/

// v2.0.0.20

#include "../include/Signal.hpp"
#include "../include/ExitCode.hpp"
#include "../include/Exception.hpp"
#include "../include/Operator.hpp"

#include <exception>
#include <iostream>
#include <new>

// Installs signal and console control event handlers, runs the console UI, and maps failures to exit codes.
int main() {
    if (!Signal::install()) {
        #ifndef _WIN32
            std::cerr << "Failed to install signal handlers. Exiting application.\n";
        #else
            std::cerr << "Failed to install console control event handlers. Exiting application.\n";
        #endif
        return ExitCode::InitializationError;
    }

    try {
        Operator::getInstance().mainMenu();
        return ExitCode::Success;
    } catch (const input_error&) {
        std::cerr << "Input error detected. Exiting application.\n";
        return ExitCode::InputError;
    } catch (const output_error&) {
        std::cerr << "Output error detected. Exiting application.\n";
        return ExitCode::OutputError;
    } catch (const signal_exception&) {
        #ifndef _WIN32
            std::cerr << "\rSignal detected. Exiting application.\n";
        #else
            std::cerr << "\rConsole control event detected. Exiting application.\n";
        #endif
        return ExitCode::SignalException;
    } catch (const mllm_exception& e) {
        std::cerr << e.what() << " detected. Exiting application.\n";
        return ExitCode::MLLMException;
    } catch (const std::bad_alloc&) {
        std::cerr << "Allocation error detected. Exiting application.\n";
        return ExitCode::AllocationError;
    } catch (const std::exception& e) {
        std::cerr << e.what() << " detected. Exiting application.\n";
        return ExitCode::UnknownException;
    }
}