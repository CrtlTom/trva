/// \file
/// This file contains the declaration of the InstructionStream class

#ifndef INSTRUCTION_STREAM_HPP
#define INSTRUCTION_STREAM_HPP

#include "instruction.hpp"
#include "stream.hpp"

// Specialisation of Stream class for Instructions.
using InstructionStream = Stream<Instruction>;

#endif
