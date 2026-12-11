#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <string>

#include <fstream>
#include <sstream>
#include <stdexcept>

// Simulated RAM for the MARIE CPU
uint16_t memory[4096] = {};


// Mnemonic instruction loader
std::unordered_map<std::string, uint8_t> instructions = {
  {"JNS", 0},
  {"LOAD", 1},
  {"STORE", 2},
  {"ADD", 3},
  {"SUBT", 4},
  {"INPUT", 5},
  {"OUTPUT", 6},
  {"HALT", 7},
  {"SKIPCOND", 8},
  {"JUMP", 9},
  {"CLEAR", 10},
  {"ADDI", 11},
  {"JUMPI", 12},
  {"LOADI", 13},
  {"STOREI", 14}
};

// Converts assembly mnemonic into a machine instruction
uint16_t encode(std::string mnemonic, uint16_t operand = 0) {
  uint8_t opcode = instructions.at(mnemonic);
  uint16_t instruction = (opcode << 12) | operand;
  return instruction;
}

void loadProgram(std::string filename) {
  std::ifstream file(filename);

  if (!file.is_open()) {
    throw std::runtime_error("Unable to open file");
  }

  std::string line;
  int address = 0;

  while (std::getline(file, line)) {
    std::istringstream stream(line);
    std::string mnemonic;

    if (!(stream >> mnemonic)) {
      continue;
    }

    if (address >= 4096) {
      throw std::runtime_error("Memory is full");
    }

    if (mnemonic == "DEC") {
      int value;
      if (!(stream >> value) || value < -32768 || value > 32767) {
        throw std::runtime_error("Invalid DEC value");
      }

      memory[address] = value;
    } else {
      int operand = 0;

      if (mnemonic != "INPUT" && mnemonic != "OUTPUT" &&
          mnemonic != "HALT" && mnemonic != "CLEAR") {
        if (!(stream >> std::hex >> operand) ||
            operand < 0 || operand > 4095) {
          throw std::runtime_error("Invalid operand");
        }
      }

      memory[address] = encode(mnemonic, operand);
    }

    address++;
  }
}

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
    if(program_counter >= 4096) {
      throw std::runtime_error("Memory access out of bound");
    }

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
  // 1000 SKIPCOND Skips next condition if a specified condition is true
  // 1010 CLEAR Set AC to zero (9)

  void execute() {
    switch (opcode) {
    case 0: // JnS
      _memory_buffer_register_ = program_counter;
      _memory_address_register_ = operand;

      memory[_memory_address_register_] = _memory_buffer_register_;

      _memory_buffer_register_ = operand;
      accumulator = _memory_buffer_register_ + 1;
      program_counter = accumulator;
      break;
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
    case 8: // SKIPCOND
      if(operand == 0x000 && accumulator < 0) {
        program_counter++;
      } else if(operand == 0x400 && accumulator == 0) {
        program_counter++;
      } else if(operand == 0x800 && accumulator > 0) {
        program_counter++;
      }
      break;
    case 9: // Jump
      program_counter = operand;
      break;
    case 10: // Clear
      accumulator = 0;
      break;
    case 11: // AddI
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];

      _memory_address_register_ = _memory_buffer_register_ & 0x0FFF;
      _memory_buffer_register_ = memory[_memory_address_register_];

      accumulator += _memory_buffer_register_;
      break;
    case 12: // JumpI
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];
      program_counter = _memory_buffer_register_ & 0x0FFF;
      break;
    case 13: // LoadI
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];

      _memory_address_register_ = _memory_buffer_register_ & 0x0FFF;
      _memory_buffer_register_ = memory[_memory_address_register_];

      accumulator = _memory_buffer_register_;
      break;
    case 14: // StoreI
      _memory_address_register_ = operand;
      _memory_buffer_register_ = memory[_memory_address_register_];

      _memory_address_register_ = _memory_buffer_register_ & 0x0FFF;
      _memory_buffer_register_ = accumulator;

      memory[_memory_address_register_] = _memory_buffer_register_;
      break;
    default:
      std::cerr << "Unsupported opcode";
      running = false;
      break;
    }
  }
};

int main() {
  std::string filename;

  std::cout << "Enter program filename: ";
  std::cin >> filename;

  loadProgram(filename);

  CPU cpu;
  cpu.run();

  return 0;
}