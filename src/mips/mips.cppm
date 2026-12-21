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
            case 0x02:
              this->srl(instruction);
              break;
            case 0x03:
              std::println("missing SRA impl");
              break;
            case 0x04:
              this->sllv(instruction);
              break;
            case 0x06:
              this->srlv(instruction);
              break;
            case 0x07:
              std::println("missing SRAV impl");
              break;
            case 0x08:
              this->jr<false>(instruction);
              break;
            case 0x09:
              this->jr<true>(instruction);
              break;
            case 0x0C:
            case 0x0D:
              std::println("missing syscall/break impl");
              break;
            case 0x10:
              this->mfhi(instruction);
              break;
            case 0x11:
              this->mthi(instruction);
              break;
            case 0x12:
              this->mflo(instruction);
              break;
            case 0x13:
              this->mfhi(instruction);
              break;
            case 0x18:
              this->mult(instruction);
              break;
            case 0x19:
              this->multu(instruction);
              break;
            case 0x1A:
              this->div(instruction);
              break;
            case 0x1B:
              this->divu(instruction);
              break;
            case 0x20:
              this->add<true>(instruction);
              break;
            case 0x21:
              this->add<false>(instruction);
              break;
            case 0x22:
              this->sub<true>(instruction);
              break;
            case 0x23:
              this->sub<false>(instruction);
              break;
            case 0x24:
              this->land(instruction);
              break;
            case 0x25:
              this->lor(instruction);
              break;
            case 0x26:
              this->lxor(instruction);
              break;
            case 0x27:
              this->nor(instruction);
              break;
            case 0x2A:
              this->slt(instruction);
              break;
            case 0x2B:
              this->sltu(instruction);
              break;
            default:
              std::println("invalid secondary bit pattern");
              break;
          }
          break;
        case 0x02:
          this->j<false>(instruction);
          break;
        case 0x08:
          this->addi<true>(instruction);
          break;
        case 0x09:
          this->addi<false>(instruction);
          break;
        case 0x0A:
          this->slti(instruction);
          break;
        case 0x0B:
          this->sltiu(instruction);
          break;
        case 0x0C:
          this->landi(instruction);
          break;
        case 0x0D:
          this->lori(instruction);
          break;
        case 0x0E:
          this->lxori(instruction);
          break;
        case 0x0F:
          this->lui(instruction);
          break;
        // COP0 instructions.
        case 0x10:
          switch (instruction.rs()) {
            case 0x04:
              this->cop0_mtc(instruction);
              break;
          }
          break;
        case 0x2B:
          this->sw(instruction);
          break;
        default:
          std::println("unexpected opcode: {}", instruction.instruction());
          break;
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

    void slt(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rs = instruction.rt();
      auto rt = instruction.rs();

      auto rs_signed = static_cast<i32>(this->reg(rs));
      auto rt_signed = static_cast<i32>(this->reg(rt));

      this->set_reg(rd, rs_signed < rt_signed);
    }

    void sltu(const MipsInstruction& instruction) {
      auto rd = instruction.rd();
      auto rs = instruction.rt();
      auto rt = instruction.rs();

      this->set_reg(rd, this->reg(rs) < this->reg(rt));
    }

    void slti(const MipsInstruction& instruction) {
      auto rs = instruction.rt();
      auto rt = instruction.rs();
      auto imm16 = instruction.imm16();

      auto rs_signed = static_cast<i32>(this->reg(rs));
      auto imm_signed = static_cast<i32>(static_cast<i16>(imm16));

      this->set_reg(rt, rs_signed < imm_signed);
    }

    void sltiu(const MipsInstruction& instruction) {
      auto rs = instruction.rt();
      auto rt = instruction.rs();
      auto imm16 = instruction.imm16();

      this->set_reg(rt,
                    this->reg(rs) < static_cast<u32>(static_cast<i16>(imm16)));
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
