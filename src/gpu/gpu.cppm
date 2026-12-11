export module gpu;
import std;
import util;

export {
  enum class GPCommand {
    Nop,
    DirectVramAccess,
    TimingControl,
    InterruptRequest,
    RenderPoly,
    RenderLines,
    RenderRect,
    RenderAttributes,
    DisplayControl,
  };

  class GP0 {
  private:
    std::bitset<32> gp0;

  public:
    [[nodiscard]] GPCommand command() const {
      auto command = bitset::bits<24, 31>(this->gp0);

      if (command == 0x01 || command == 0x02 || command == 0x80 ||
          command == 0xA0 || command == 0xC0) {
        return GPCommand::DirectVramAccess;
      } else if (command == 0x03) {
        return GPCommand::TimingControl;
      } else if (command == 0x1F) {
        return GPCommand::InterruptRequest;
      } else if (command >= 0x20 && command <= 0x3F) {
        return GPCommand::RenderPoly;
      } else if (command >= 0x40 && command <= 0x5F) {
        return GPCommand::RenderLines;
      } else if (command >= 0x60 && command <= 0x7F) {
        return GPCommand::RenderRect;
      } else if (command >= 0xE1 && command <= 0xE6) {
        return GPCommand::RenderAttributes;
      } else {
        return GPCommand::Nop;
      }
    }
  };

  class GP1 {
  private:
    std::bitset<32> gp1;
  };

  class GPUStat {
  private:
    std::bitset<32> gpustat;

  public:
    [[nodiscard]] u32 texture_page_x() const {
      return bitset::bits<0, 3>(this->gpustat);
    }
    [[nodiscard]] u32 texture_page_y() const {
      return bitset::bits<4, 4>(this->gpustat);
    }
  };

  class Gpu {};
}
