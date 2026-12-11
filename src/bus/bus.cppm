export module bus;
import std;
import gpu;
import util;

export {
  class Interconnect {
  public:
    virtual u8 read8(u32 address) = 0;
    virtual u16 read16(u32 address) = 0;
    virtual u32 read32(u32 address) = 0;

    virtual void write8(u32 address, u8 val) = 0;
    virtual void write16(u32 address, u16 val) = 0;
    virtual void write32(u32 address, u32 val) = 0;
  };

  class Bus : Interconnect {
  public:
    u8 read8(u32 address) override;
    u16 read16(u32 address) override;
    u32 read32(u32 address) override;
    void write8(u32 address, u8 val) override;
    void write16(u32 address, u16 val) override;
    void write32(u32 address, u32 val) override;

  private:
    std::vector<u32> main_ram;
    Gpu gpu;
  };
}
