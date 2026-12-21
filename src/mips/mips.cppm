export module mips;
import std;
import util;
import bus;

export {
  class MipsInstruction {
  private:
    u32 opcode;

  public:
    [[nodiscard]] constexpr u32 instruction() const { return this->opcode; }
    [[nodiscard]] constexpr u32 primary() const {
      return (this->opcode >> 26) & 0x3F;
    }
    [[nodiscard]] constexpr u32 secondary() const {
      return this->opcode & 0x3F;
    }

    [[nodiscard]] constexpr u32 rt() const {
      return (this->opcode >> 16) & 0x1F;
    }
    [[nodiscard]] constexpr u32 rs() const {
      return (this->opcode >> 21) & 0x1F;
    }
    [[nodiscard]] constexpr u32 rd() const {
      return (this->opcode >> 11) & 0x1F;
    }

    [[nodiscard]] constexpr u32 imm5() const {
      return (this->opcode >> 6) & 0x1F;
    }
    [[nodiscard]] constexpr u32 imm16() const { return this->opcode & 0xFFFF; }
    [[nodiscard]] constexpr u32 imm26() const {
      return this->opcode & 0x03FF'FFFF;
    }

    MipsInstruction(u32 opcode) : opcode(opcode) {};
  };

  class MipsR3000A {
  private:
    std::array<u32, 32> registers;
    u32 program_counter;
    u32 hi, lo;

    Bus bus;
    MipsInstruction delay_slot = 0x00;

    [[nodiscard]] constexpr bool overflow(u32 a, u32 b) {
      return b > (std::numeric_limits<u32>::max() - a);
    }

  public:
    [[nodiscard]] constexpr u32 reg(u32 r) const { return this->registers[r]; };
    [[nodiscard]] constexpr u32 pc() const { return this->program_counter; }
    [[nodiscard]] constexpr u32 high() const { return this->hi; }
    [[nodiscard]] constexpr u32 low() const { return this->lo; }

    void set_reg(u32 r, u32 value) {
      this->registers[r] = value;
      this->registers[0] = 0;
    };

    void set_pc(u32 value) { this->program_counter = value; }
    void set_hi(u32 value) { this->hi = value; }
    void set_lo(u32 value) { this->lo = value; }

    void tick() {
      auto instruction = this->delay_slot;
      this->delay_slot =
          MipsInstruction(this->bus.read32(this->program_counter));

      // TODO: decode and exec.
      switch (instruction.primary()) {
        // "SPECIAL" instructions.
        case 0x00:
          switch (instruction.secondary()) {
            case 0x00:
              this->sll(instruction);
              break;
            case 0x25:
              this->lor(instruction);
              break;
          }
          break;
        case 0x0F:
          this->lui(instruction);
          break;
        case 0x0D:
          this->lori(instruction);
          break;
        case 0x2B:
          this->sw(instruction);
        case 0x08:
          this->addi<true>(instruction);
          break;
        case 0x09:
          this->addi<false>(instruction);
          break;
        case 0x02:
          this->j<false>(instruction);
          break;
        // COP0 instructions.
        case 0x10:
          switch (instruction.rs()) {
            case 0x04:
              this->cop0_mtc(instruction);
              break;
          }
          break;
        default:
          std::println("unexpected opcode: {}", instruction.instruction());
      }

      this->program_counter += 4;
    }

    template <bool OVERFLOW> void add(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rt = instruction.rt();
      auto rs = instruction.rs();

      auto result = this->reg(rs) + this->reg(rt);

      if (OVERFLOW) {
        // TODO: trigger exception if overflow occured.
        if (!this->overflow(this->reg(rs), this->reg(rt))) {
          this->set_reg(rd, result);
        }
      } else {
        this->set_reg(rd, result);
      }
    }

    template <bool OVERFLOW> void addi(const MipsInstruction& instruction) {
      auto rt = instruction.rt();
      auto rs = instruction.rs();
      auto imm16 = static_cast<u16>(instruction.imm16());

      auto result = this->reg(rs) + std::bit_cast<i16>(imm16);

      if (OVERFLOW) {
        // TODO: trigger exception if overflow occured.
        if (!this->overflow(this->reg(rs), imm16)) {
          this->set_reg(rt, result);
        }
      } else {
        this->set_reg(rt, result);
      }
    }

    template <bool OVERFLOW> void sub(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rt = instruction.rt();
      auto rs = instruction.rs();

      auto result = this->reg(rs) - this->reg(rt);

      if (OVERFLOW) {
        // TODO: trigger exception if overflow occured.
        if (this->reg(rs) >= this->reg(rt)) {
          this->set_reg(rd, result);
        }
      } else {
        this->set_reg(rd, result);
      }
    }

    void land(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      this->set_reg(rd, this->reg(rs) & this->reg(rt));
    }

    void lor(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      this->set_reg(rd, this->reg(rs) | this->reg(rt));
    }

    void lxor(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      this->set_reg(rd, this->reg(rs) ^ this->reg(rt));
    }

    void nor(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      this->set_reg(rd, 0xFFFF'FFFF ^ (this->reg(rs) | this->reg(rt)));
    }

    void landi(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      auto imm16 = instruction.imm16();
      this->set_reg(rt, this->reg(rs) & imm16);
    }

    void lori(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      auto imm16 = instruction.imm16();
      this->set_reg(rt, this->reg(rs) | imm16);
    }

    void lxori(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      auto imm16 = instruction.imm16();
      this->set_reg(rt, this->reg(rs) ^ imm16);
    }

    void sll(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rt = instruction.rt();
      auto imm = instruction.imm5();
      this->set_reg(rd, this->reg(rt) << imm);
    }

    void srl(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rt = instruction.rt();
      auto imm = instruction.imm5();
      this->set_reg(rd, this->reg(rt) >> imm);
    }

    void sllv(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rt = instruction.rt();
      auto rs = instruction.rs();
      this->set_reg(rd, this->reg(rt) << (this->reg(rs) & 0x1F));
    }

    void srlv(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rt = instruction.rt();
      auto rs = instruction.rs();
      this->set_reg(rd, this->reg(rt) >> (this->reg(rs) & 0x1F));
    }

    void lui(const MipsInstruction& instruction) {
      auto rt = instruction.rt();
      auto imm16 = instruction.imm16();
      this->set_reg(rt, imm16 << 16);
    }

    void mult(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();

      auto result = static_cast<u64>(std::bit_cast<i32>(this->reg(rs)) *
                                     std::bit_cast<i32>(this->reg(rt)));

      this->set_hi(result >> 32);
      this->set_lo(result & 0xFFFF'FFFF);
    }

    void multu(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();

      auto result = static_cast<u64>(this->reg(rs) * this->reg(rt));

      this->set_hi(result >> 32);
      this->set_lo(result & 0xFFFF'FFFF);
    }

    void div(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();

      auto lo = static_cast<u64>(std::bit_cast<i32>(this->reg(rs)) /
                                 std::bit_cast<i32>(this->reg(rt)));
      auto hi = static_cast<u64>(std::bit_cast<i32>(this->reg(rs)) %
                                 std::bit_cast<i32>(this->reg(rt)));

      this->set_lo(lo);
      this->set_hi(hi);
    }

    void divu(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();

      this->set_lo(this->reg(rs) / this->reg(rt));
      this->set_hi(this->reg(rs) % this->reg(rt));
    }

    void mfhi(const MipsInstruction& instruction) {
      this->set_reg(instruction.rd(), this->hi);
    }

    void mflo(const MipsInstruction& instruction) {
      this->set_reg(instruction.rd(), this->lo);
    }

    void mthi(const MipsInstruction& instruction) {
      this->set_hi(this->reg(instruction.rs()));
    }

    void mtlo(const MipsInstruction& instruction) {
      this->set_lo(this->reg(instruction.rs()));
    }

    template <bool RETURN> void j(const MipsInstruction& instruction) {
      auto imm26 = instruction.imm26();

      if (RETURN) {
        this->set_reg(31, this->program_counter + 8);
      }

      this->set_pc((this->program_counter & 0xF000'0000) + (imm26 << 2));
    }

    template <bool RETURN> void jr(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rd = instruction.rd();

      if (RETURN) {
        this->set_reg(rd, this->program_counter + 8);
      }

      this->set_pc(this->reg(rs));
    }

    // TODO: make template with other branch conditions?
    void bne(const MipsInstruction& instruction) {
      auto rs = instruction.rs();
      auto rt = instruction.rt();
      auto imm16 = instruction.imm16();

      if (this->reg(rs) != this->reg(rt)) {
        this->set_pc(this->program_counter + 4 +
                     (static_cast<u32>(static_cast<i16>(imm16)) << 2));
      }
    }

    void sw(const MipsInstruction& instruction) {
      auto rt = instruction.rt();
      auto rs = instruction.rs();
      auto imm16 = static_cast<u32>(static_cast<i16>(instruction.imm16()));
      this->bus.write32(imm16 + this->reg(rs), this->reg(rt));
    }

    void cop0_mtc(const MipsInstruction& instruction) {
      std::println("unhandled cop0 register");
    }

    MipsR3000A() { this->program_counter = 0xBFC0'0000; };
  };
}
