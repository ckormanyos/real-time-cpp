///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_cpu.h>

extern "C" auto mcal_cpu_nop() -> void;

extern "C" auto mcal_cpu_nop() -> void
{
  mcal::cpu::nop();
}
