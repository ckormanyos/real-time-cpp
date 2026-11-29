///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_wdg.h>
#include <mcal_reg.h>

auto mcal::wdg::init(const config_type*) -> void
{
  // Disable the watchdog timer.

  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t, mcal::reg::wdte,  std::uint8_t { UINT8_C(0xAC) }>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t, mcal::reg::rcm,   std::uint8_t { UINT8_C(1) }>::reg_set();
  mcal::reg::reg_access_static<std::uint32_t, std::uint8_t, mcal::reg::wdtm2, std::uint8_t { UINT8_C(0) }>::reg_set();
}

extern "C"
auto wdg_init(void) -> void;

extern "C"
auto wdg_init(void) -> void
{
  mcal::wdg::init(nullptr);
}
