///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2007 - 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_gpt.h>

#include <chrono>

auto mcal::gpt::secure::get_time_elapsed() -> mcal::gpt::value_type
{
  // Return the system tick with a resolution of 1us.
  const auto now_micro_sec =
    std::chrono::duration_cast<std::chrono::microseconds>
    (
      std::chrono::steady_clock::now().time_since_epoch()
    );

  return static_cast<mcal::gpt::value_type>(now_micro_sec.count());
}
