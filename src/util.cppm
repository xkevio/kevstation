export module util;
import std;

export {
  using u8 = std::uint8_t;
  using u16 = std::uint16_t;
  using u32 = std::uint32_t;
  using u64 = std::uint64_t;

  using i8 = std::int8_t;
  using i16 = std::int16_t;
  using i32 = std::int32_t;
  using i64 = std::int64_t;

  namespace bitset {
  // Extract bits from `FROM` to `TO` (inclusive).
  template <u32 FROM, u32 TO> constexpr u32 bits(const std::bitset<32> &x) {
    static_assert(TO >= FROM,
                  "range start must be smaller or equal than range end");
    constexpr auto width = TO - FROM + 1;
    return (x.to_ulong() >> FROM) & ((1 << width) - 1);
  }

  // Set bits from `FROM` to `TO` (inclusive).
  template <u32 FROM, u32 TO>
  constexpr void set_bits(std::bitset<32> &x, u32 val) {
    constexpr auto width = TO - FROM + 1;
    constexpr auto mask = std::bitset<32>{((1 << width) - 1) << FROM};
    (x & ~mask) | std::bitset<32>{val << FROM};
  }
  } // namespace bitset
}
