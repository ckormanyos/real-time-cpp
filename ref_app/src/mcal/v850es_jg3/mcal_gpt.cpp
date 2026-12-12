///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2007 - 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_gpt.h>
#include <mcal_reg.h>
#include <util/utility/util_attribute.h>

namespace
{
  // The one (and only one) system tick.
  volatile std::uint32_t mcal_gpt_system_tick_lo { };
  volatile std::uint32_t mcal_gpt_system_tick_hi { };

  auto gpt_is_initialized() -> bool& ATTRIBUTE(used, noinline);

  auto gpt_is_initialized() -> bool&
  {
    static auto is_init = bool { };

    return is_init;
  }
}

auto mcal::gpt::init(const config_type*) -> void
{
  // Define the TMM0 timer compare register value 256us at 20MHz.
  constexpr std::uint16_t timer_cmp_256us { static_cast<std::uint16_t>((256U * 20U) - 1U) };

  // Configure the TMM0 timer for continuous compare and reset at 1024us.
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::tm0ctl0,  std::uint8_t  { UINT8_C(0) }>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint16_t, mcal::reg::tm0cmp0,  timer_cmp_256us>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::tm0eqic0, std::uint8_t  { UINT8_C(7) }>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::tm0ctl0,  std::uint8_t  { UINT8_C(0x80) }>::reg_set();

  // Set the is-initialized indication flag.
  gpt_is_initialized() = true;
}

auto mcal::gpt::secure::get_time_elapsed() -> value_type
{
  if(gpt_is_initialized())
  {
    std::uint32_t sys_tick_hi_1;
    std::uint32_t sys_tick_lo;
    std::uint32_t sys_tick_hi_2;

    do
    {
      sys_tick_hi_1 = mcal_gpt_system_tick_hi;
      sys_tick_lo   = mcal_gpt_system_tick_lo;
      sys_tick_hi_2 = mcal_gpt_system_tick_hi;
    }
    while(sys_tick_hi_1 != sys_tick_hi_2);

    return (static_cast<value_type>(sys_tick_hi_1) << 32U) | sys_tick_lo;
  }
  else
  {
    return value_type { };
  }
}

extern "C"
void timer_isr(void) ATTRIBUTE(interrupt);

extern "C"
void timer_isr(void)
{
  const auto sys_tick_lo_previous = mcal_gpt_system_tick_lo;
  const auto sys_tick_lo = static_cast<std::uint32_t>(sys_tick_lo_previous + UINT32_C(0x100));

  mcal_gpt_system_tick_lo = sys_tick_lo;

  if(sys_tick_lo < sys_tick_lo_previous)
  {
    const auto sys_tick_hi = static_cast<std::uint32_t>(mcal_gpt_system_tick_hi + UINT32_C(1));

    mcal_gpt_system_tick_hi = sys_tick_hi;
  }
}
