// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <exception>

// Base type for MLLM exceptions.
class mllm_exception : public std::exception {
    public: const char* what() const noexcept override { return "MLLM exception"; }
};

class  input_error     : public mllm_exception {}; // Exception thrown if an input operation fails.
class output_error     : public mllm_exception {}; // Exception thrown if an output operation fails.
class signal_exception : public mllm_exception {}; // Exception thrown if a signal or console control event is delivered.