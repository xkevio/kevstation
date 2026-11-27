#include "mips.hpp"

/* MipsR3000A function definitions. */

MipsR3000A::MipsR3000A() = default;

u32 MipsR3000A::reg(u32 r) const { return this->registers[r]; }
u32 MipsR3000A::pc() const { return this->program_counter; }
u32 MipsR3000A::hi_lo() const { return this->high_low; }

void MipsR3000A::set_reg(u32 r, u32 value) {
  this->registers[r] = value;
  this->registers[0] = 0;
}

void MipsR3000A::set_pc(u32 value) { this->program_counter = value; }
void MipsR3000A::set_hi_lo(u32 value) { this->high_low = value; }

void MipsR3000A::sll(const MipsInstruction &instruction) {
  auto rd = instruction.rd();
  auto rt = instruction.rt();
  auto imm = instruction.imm5();
  this->set_reg(rd, this->reg(rt) << imm);
}

void MipsR3000A::srl(const MipsInstruction &instruction) {
  auto rd = instruction.rd();
  auto rt = instruction.rt();
  auto imm = instruction.imm5();
  this->set_reg(rd, this->reg(rt) >> imm);
}

void MipsR3000A::sllv(const MipsInstruction &instruction) {
  auto rd = instruction.rd();
  auto rt = instruction.rt();
  auto rs = instruction.rs();
  this->set_reg(rd, this->reg(rt) << (this->reg(rs) & 0x1F));
}

void MipsR3000A::srlv(const MipsInstruction &instruction) {
  auto rd = instruction.rd();
  auto rt = instruction.rt();
  auto rs = instruction.rs();
  this->set_reg(rd, this->reg(rt) >> (this->reg(rs) & 0x1F));
}

/* MipsInstruction function definitions. */

u32 MipsInstruction::instruction() const { return this->opcode; }
u32 MipsInstruction::primary() const { return (this->opcode >> 26) & 0x3F; }
u32 MipsInstruction::secondary() const { return this->opcode & 0x3F; }

u32 MipsInstruction::rt() const { return (this->opcode >> 16) & 0x1F; }
u32 MipsInstruction::rs() const { return (this->opcode >> 21) & 0x1F; }
u32 MipsInstruction::rd() const { return (this->opcode >> 11) & 0x1F; }

u32 MipsInstruction::imm5() const { return (this->opcode >> 6) & 0x1F; }
u32 MipsInstruction::imm16() const { return this->opcode & 0xFFFF; }
u32 MipsInstruction::imm26() const { return this->opcode & 0x03FF'FFFF; }
