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

  int16_t input_register;
  int16_t output_register;

  bool running;
public:
  CPU() {
    program_counter = 0;
    accumulator = 0;
    instruction_register = 0;
    _memory_address_register_ = 0;
    _memory_buffer_register_ = 0;
    
    opcode = 0;
    operand = 0;

    input_register = 0;
    output_register = 0;
    
    running = true;
  }

  // Fetch the next instruction from memory
  void fetch() {
    _memory_address_register_ = program_counter;
    _memory_buffer_register_ = memory[_memory_address_register_];
    instruction_register = _memory_buffer_register_;
    program_counter += 1;
  }

  // Decode instruction register to determine what action to perform
  // Separates the 16 bit instruction into two parts
  void decode() {
    // Extract the upper 4 bits from the Instruction Register (opcode)
    opcode = instruction_register >> 12; // Shift the instruction register 12 bits to the right
    operand = instruction_register & 0b0000111111111111; // Extract the operand, we want to remove the upper four bits

    // Extract the lower 12 bits (operand)
  }

  // CPU's execution cycle
  void run() {
    while(running) {
      fetch();
      decode();
      execute();
    }
  }

  // Each opcode corresponds to a specific CPU instruction
  // 0001 LOAD Load memory into AC (1)
  // 0010 STORE Store AC into memory (2)
  // 0011 ADD Add memory value to AC (3)
  // 0100 SUBT Subtract memory value from AC (4)
  // 0101 INPUT Receive Input (5)
  // 0110 OUTPUT Display AC (6)
  // 0111 HALT Stop execution (7)
  // 1001 JUMP Change the PC (8)
  // 1010 CLEAR Set AC to zero (9)

  void execute() {
    switch (opcode) {
    case 1: // LOAD
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];
      accumulator = _memory_buffer_register_;
      break;
    case 2: // Store
      _memory_address_register_ = operand;
      _memory_buffer_register_ = accumulator;
      memory[_memory_address_register_] = _memory_buffer_register_;
      break;
    case 3: // Add
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];
      accumulator += _memory_buffer_register_;
      break;
    case 4: // Subtract
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];
      accumulator -= _memory_buffer_register_;
      break;
    case 5: // Input
      std::cout << "Enter a value: ";
      std::cin >> input_register;
      accumulator = input_register;
      break;
    case 6: // Output
      output_register = accumulator;
      std::cout << "Accumulator's Value: " << output_register << "\n";
      break;
    case 7: // Halt
      running = false;
      break;
    case 8: // Jump
      program_counter = operand;
      break;
    case 9: // Clear
      program_counter = 0;
      accumulator = 0;
      instruction_register = 0;
      _memory_address_register_ = 0;
      _memory_buffer_register_ = 0;
      opcode = 0;
      operand = 0;
      break;
    default:
      std::cerr << "Unsupported opcode";
      break;
    }
  }
};

int main() {
  // Declare and initialize CPU registers: AC, PC, IR, MAR, and MBR
}
