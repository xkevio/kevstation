#include <array>
#include <cstdint>

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

class MipsInstruction {
private:
  u32 opcode;

public:
  [[nodiscard]] u32 instruction() const;
  [[nodiscard]] u32 primary() const;
  [[nodiscard]] u32 secondary() const;

  [[nodiscard]] u32 rt() const;
  [[nodiscard]] u32 rs() const;
  [[nodiscard]] u32 rd() const;

  [[nodiscard]] u32 imm5() const;
  [[nodiscard]] u32 imm16() const;
  [[nodiscard]] u32 imm26() const;

  MipsInstruction(u32 opcode) : opcode(opcode) {};
};

class MipsR3000A {
private:
  std::array<u32, 32> registers;
  u32 program_counter;
  u32 high_low;

public:
  [[nodiscard]] u32 reg(u32 r) const;
  [[nodiscard]] u32 pc() const;
  [[nodiscard]] u32 hi_lo() const;

  void set_reg(u32 r, u32 value);
  void set_pc(u32 value);
  void set_hi_lo(u32 value);

  void sll(const MipsInstruction &instruction);
  void srl(const MipsInstruction &instruction);
  void sllv(const MipsInstruction &instruction);
  void srlv(const MipsInstruction &instruction);

  MipsR3000A();
};
