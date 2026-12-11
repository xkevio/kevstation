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
      switch (gp0.to_ulong() >> 24) {
      case 0x01:
      case 0x02:
      case 0x80:
      case 0xA0:
      case 0xC0:
        return GPCommand::DirectVramAccess;
      case 0x03:
        return GPCommand::TimingControl;
      case 0x1F:
        return GPCommand::InterruptRequest;
      default:
        return GPCommand::Nop; // TODO: check for ranges which switch-case
                               // cannot do smh
      }
    }
  };

  class Gpu {};
}
