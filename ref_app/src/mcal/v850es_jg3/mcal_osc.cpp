///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_cpu.h>
#include <mcal_osc.h>
#include <mcal_reg.h>

auto mcal::osc::init(const config_type*) -> void
{
  // Enable the PLL for 20MHz operation.

  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::prcmd,  std::uint8_t  { UINT8_C(0) }>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::pcc,    std::uint8_t  { UINT8_C(0) }>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::pllctl, std::uint8_t  { UINT8_C(3) }>::reg_set();

  while(mcal::reg::reg_access_static<std::uint32_t, std::uint8_t,  mcal::reg::lockr>::reg_get() != std::uint8_t { UINT8_C(0) })
  {
    mcal::cpu::nop();
  }
}

extern "C"
auto pll_init(void) -> void;

extern "C"
auto pll_init(void) -> void
{
  mcal::osc::init(nullptr);
}
