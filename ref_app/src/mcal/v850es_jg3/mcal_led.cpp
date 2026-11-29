///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2007 - 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_led.h>
#include <mcal_led/mcal_led_boolean_state_base.h>
#include <mcal_reg.h>

class led_v850es_jg3_starter : public mcal::led::led_boolean_state_base
{
public:
  led_v850es_jg3_starter() noexcept
  {
    // Initialize the LED port pin
    // to output high (LED off).
    mcal::reg::reg_access_static<std::uint32_t, std::uint8_t, mcal::reg::p3l,  std::uint8_t { UINT8_C(6) }>::bit_set();
    mcal::reg::reg_access_static<std::uint32_t, std::uint8_t, mcal::reg::pm3l, std::uint8_t { UINT8_C(6) }>::bit_clr();
  }

  auto toggle() noexcept -> void override
  {
    // Toggle the LED port pin.
    mcal::reg::reg_access_static<std::uint32_t, std::uint8_t, mcal::reg::p3l,  std::uint8_t { UINT8_C(6) }>::bit_xor();

    {
      using base_class_type = led_boolean_state_base;

      base_class_type::toggle();
    }
  }
};

mcal::led::led_base& mcal::led::led0()
{
  using led0_led_type = led_v850es_jg3_starter;

  static led0_led_type l0 { };

  return l0;
}
