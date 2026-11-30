///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <cmath>
#include <limits>
#include <numbers>

// Check that GCC and Clang do not use (-ffast-math / -Ofast / -funsafe-math-optimizations)
#if defined(__GNUC__) || defined(__clang__)
  #if defined(__FAST_MATH__) || defined(__FINITE_MATH_ONLY__) && (__FINITE_MATH_ONLY__ > 0)
    #error "Strict IEEE-754 math is required: disable -ffast-math / -Ofast."
  #endif
#endif

// Check that MSVC does not use (/fp:fast)
#if defined(_MSC_VER)
  #if defined(_M_FP_FAST)
    #error "Strict IEEE-754 math is required: compile with /fp:precise or /fp:strict instead of /fp:fast."
  #endif
#endif

namespace local
{
  namespace detail
  {
    using float_type = float;

    // Exercise a compile-time sanity check detecting 32-bit built-in float.
    constexpr bool
      result_float_type_is_ok
      {
           (std::numeric_limits<float_type>::radix == 2)
        && (std::numeric_limits<float_type>::digits >= 24)
        && (std::numeric_limits<float_type>::min_exponent <= -125)
        && (std::numeric_limits<float_type>::max_exponent >= 128)
      };

    static_assert(result_float_type_is_ok,  "Error: Wrong width of float_type");
  } // namespace detail

  auto test_stl_numbers_answer() -> bool;
  auto test_stl_numbers_egamma() -> bool;
} // namespace local

auto test_stl_sanity_numbers() -> bool;

auto test_stl_sanity_numbers() -> bool
{
  return
    (
         local::test_stl_numbers_answer()
      && local::test_stl_numbers_egamma()
    );
}

auto local::test_stl_numbers_answer() -> bool
{
  using namespace std::numbers;
  using detail::float_type;

  // Evaluates to 1 + (1 + 2 + 1 + 1) = 6.00000000F
  const auto x =   std::sqrt(inv_pi_v<float_type>) / inv_sqrtpi_v<float_type>
                 + (
                       std::log(std::exp2(log2e_v<float_type>))
                     + 2.0F
                     + sqrt3_v<float_type> * inv_sqrt3_v<float_type>
                     + std::exp(0.0F)
                   );

  // Evaluates to 1 + 2 + 1 + 2 - (-1) = 7.00000000F
  const auto v =   phi_v<float_type> * (phi_v<float_type> - 1.0F)
                 + 1.0F / std::log2(sqrt2_v<float_type>)
                 + log10e_v<float_type> * ln10_v<float_type>
                 + std::pow(e_v<float_type>, ln2_v<float_type>)
                 - std::cos(pi_v<float_type>);

  const int the_answer { static_cast<int>(x * v) };

  const bool result_the_answer_is_ok { (the_answer == 42) };

  return result_the_answer_is_ok;
}

auto local::test_stl_numbers_egamma() -> bool
{
  using namespace std::numbers;
  using detail::float_type;

  bool result_egamma_is_ok { false };

  {
    // Select an optimal binary step (2^-6) for applying a 4-point
    // central difference rule for differentiation, here using
    // 32-bit float.
    constexpr float_type h { 0.015625F };

    // Use a 4-point central difference rule:
    // f'(x) approx (-f(x + 2h) + 8f(x + h) - 8f(x - h) + f(x - 2h)) / (12h)
    const float_type g_p2 { std::tgamma(1.0F + (2.0F * h)) };
    const float_type g_p1 { std::tgamma(1.0F + h) };
    const float_type g_m1 { std::tgamma(1.0F - h) };
    const float_type g_m2 { std::tgamma(1.0F - (2.0F * h)) };

    // Compare with:
    // N[-D[Gamma[x], x] /. x -> 1, 40]
    //   0.5772156649015328606065120900824024310422...
    const float_type approx_egamma { -(-g_p2 + (8.0F * g_p1) - (8.0F * g_m1) + g_m2) / (12.0F * h) };

    // Compute the relative error. This works whether approx_egamma
    // is slightly above or below egamma_v<detail::float_type>
    const float_type rel_error { std::fabs(1.0F - (approx_egamma / egamma_v<float_type>)) };

    // The tolerance of 1e-5F (approx 84 ULPs in 32-bit float).
    // This easily accommodates the approximate 2.5e-6F actual error.
    constexpr float_type tolerance { 1.0e-5F };

    result_egamma_is_ok = (rel_error < tolerance);
  }

  return result_egamma_is_ok;
}
