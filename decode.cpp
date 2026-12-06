#include <cstdint>
#include <iostream>

int main() {
  // without 0b at the front causes an overflow warning because C++ interprets
  // numbers starting with 0 as a octal (base 8) not binary
  uint16_t instruction_register = 0b0001100000000101;
  uint8_t opcode;

  opcode = instruction_register >> 12;
  // static_cast<int>() is necessary because uint8_t is typically an unsigned
  // char
  std::cout << static_cast<int>(opcode);
}