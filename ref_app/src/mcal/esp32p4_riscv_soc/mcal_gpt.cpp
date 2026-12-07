///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2022 - 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_gpt.h>
#include <mcal_reg.h>

#include <limits>

extern "C"
{
  extern auto osGetActiveCore(void) -> std::uint32_t;
}

namespace
{
  auto gpt_is_initialized_core0() -> bool& __attribute__((used, noinline));
  auto gpt_is_initialized_core1() -> bool& __attribute__((used, noinline));

  auto gpt_is_initialized_core0() -> bool& { static bool is_init { }; return is_init; }
  auto gpt_is_initialized_core1() -> bool& { static bool is_init { }; return is_init; }

  auto read_consistent_mtime() -> std::uint64_t
  {
    std::uint32_t mtime_hi_1;
    std::uint32_t mtime_lo;
    std::uint32_t mtime_hi_2;

    do
    {
      mtime_hi_1 = mcal::reg::reg_access_static<std::uint32_t, std::uint32_t, mcal::reg::clint_mtimeh>::reg_get();
      mtime_lo   = mcal::reg::reg_access_static<std::uint32_t, std::uint32_t, mcal::reg::clint_mtime>::reg_get();
      mtime_hi_2 = mcal::reg::reg_access_static<std::uint32_t, std::uint32_t, mcal::reg::clint_mtimeh>::reg_get();
    }
    while(mtime_hi_1 != mtime_hi_2);

    return (static_cast<std::uint64_t>(mtime_hi_1) << 32U) | mtime_lo;
  }
}

auto mcal::gpt::init(const config_type*) -> void
{
  const std::uint32_t core_id { ::osGetActiveCore() };

  if(core_id == std::uint32_t { UINT8_C(0) })
  {
    gpt_is_initialized_core0() = true;
  }
  else
  {
    gpt_is_initialized_core1() = true;
  }

  // Set the MTIME timeout to essentially infinite.
  mcal::reg::reg_access_static<std::uint32_t, std::uint64_t, mcal::reg::clint_mtimecmp, (std::numeric_limits<std::uint64_t>::max)()>::reg_set();
}

auto mcal::gpt::secure::get_time_elapsed() -> mcal::gpt::value_type
{
  std::uint64_t tick_unscaled { };

  if(gpt_is_initialized_core0())
  {
    tick_unscaled = read_consistent_mtime();

    tick_unscaled = static_cast<std::uint64_t>(static_cast<std::uint64_t>(tick_unscaled + 160U) / 320U);
  }

  return static_cast<mcal::gpt::value_type>(tick_unscaled);
}

auto mcal::gpt::secure::get_time_elapsed_core1() -> mcal::gpt::value_type
{
  std::uint64_t tick_unscaled { };

  if(gpt_is_initialized_core1())
  {
    tick_unscaled = read_consistent_mtime();

    tick_unscaled = static_cast<std::uint64_t>(static_cast<std::uint64_t>(tick_unscaled + 160U) / 320U);
  }

  return static_cast<mcal::gpt::value_type>(tick_unscaled);
}
