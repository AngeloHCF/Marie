#include <cstdint>
#include <iostream>

// Simulated RAM for the MARIE CPU
uint16_t memory[4096] = {};

class CPU {
private:
  int16_t accumulator;
  uint16_t program_counter;
  uint16_t instruction_register;
  uint16_t _memory_address_register_;
  uint16_t _memory_buffer_register_;

  uint8_t opcode;
  uint16_t operand;

public:
  CPU() {
    program_counter = 0;
    accumulator = 0;
    instruction_register = 0;
    _memory_address_register_ = 0;
    _memory_buffer_register_ = 0;
  }

  // Fetch the next instruction from memory
  void fetch() {
    _memory_address_register_ = program_counter;
    _memory_buffer_register_ = memory[_memory_address_register_];
    instruction_register = _memory_buffer_register_;
    program_counter += 1;
  }

  // Decode instruction register to determine what action to perform
  void decode() {
    // Extract the upper 4 bits from the Instruction Register (opcode)

    // Extract the lower 12 bits (operand)
  }
};

int main() {
  // Declare and initialize CPU registers: AC, PC, IR, MAR, and MBR
}