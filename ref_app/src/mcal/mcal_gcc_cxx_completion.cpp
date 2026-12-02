///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2007 - 2026.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <mcal_cpu.h>
#include <mcal_gpt.h>

#include <cstddef>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-declarations"
#endif

void* operator new(std::size_t size)
{
  // This is a naive and not completely functional
  // implementation of operator new(). In particular, there is
  // no sensible momory management or reaction to buffer overflow.
  volatile static std::uint8_t  buffer[std::size_t { UINT8_C(16) }];
  volatile static std::uint8_t* get_ptr = buffer;

  // Get the newly allocated pointer.
  volatile std::uint8_t* p { get_ptr };

  // Does this allocation overflow the top of the buffer?
  const bool is_overflow { ((get_ptr + size) >= (buffer + sizeof(buffer))) };

  // Increment the pointer for next time.
  // But only do this if the buffer does *not* overflow.
  if(is_overflow)
  {
    // TBD: Is any sensible error reaction possible here?
  }
  else
  {
    get_ptr += size;
  }

  return static_cast<void*>(const_cast<std::uint8_t*>(p));
}

void operator delete(void*)              noexcept { }
#if (defined(__GNUC__) && (__GNUC__ >= 12))
#else
void operator delete(void*, void*)       noexcept { }
#endif
#if(__cplusplus >= 201400L)
void operator delete(void*, std::size_t) noexcept { }
#endif

extern "C"
{
  typedef struct file_tag
  {
    void* file_dummy;
  }
  FILE;

  // Declarations of patched functions.

  // Provide stubbed copies of certain functions declared in <stdlib.h> and <cstdlib>.
  // Also provide stubbed copies of certain empirically found library functions
  // and objects.

  struct stat;

  #if !defined(__clang__)
  int         fprintf             (FILE*, const char*, ... );
  #endif
  void        abort               ()                        __attribute__((noreturn));
  int         atexit              (void (*)());
  int         at_quick_exit       (void (*)());
  void        _Exit               (int)                     __attribute__((noreturn));
  void        exit                (int)                     __attribute__((noreturn));
  void        quick_exit          (int)                     __attribute__((noreturn));
  void        _exit               (int)                     __attribute__((noreturn));
  int         _isatty             (int);
  int         _lseek              (int, long, int);
  int         _open               (const char*, int, int);
  int         _close              (int);
  int         _read               (int, char*, int);
  int         _write              (int, const char*, int);
  int         _fstat(              int, struct stat*);
  const void* _sbrk               (int);
  int         _getpid             ();
  int         _kill               (int, int);
  int         _getentropy         (void*, std::size_t);
  void        __cxa_pure_virtual  ();
  char*       __cxa_demangle      (const char*, char*, size_t*, int*);

  // Implementations of patched functions.

  #if !defined(__clang__)
  int         fprintf             (FILE*, const char*, ... )          { return -1; }
  #endif
  void        abort               ()                                  { for(;;) { mcal::cpu::nop(); } }
  int         atexit              (void (*)())                        { return 0; }
  int         at_quick_exit       (void (*)())                        { return 0; }
  void        _Exit               (int)                               { for(;;) { mcal::cpu::nop(); } }
  void        exit                (int)                               { for(;;) { mcal::cpu::nop(); } }
  void        quick_exit          (int)                               { _Exit(0); }
  void        _exit               (int)                               { for(;;) { mcal::cpu::nop(); } }
  int         _isatty             (int)                               { return  1; }
  int         _lseek              (int, long, int)                    { return  0; }
  int         _open               (const char*, int, int)             { return -1; }
  int         _close              (int)                               { return -1; }
  int         _read               (int, char*, int)                   { return  0; }
  int         _write              (int, const char*, int)             { return  0; }
  int         _fstat              (int, struct stat*)                 { return  0; }
  const void* _sbrk               (int)                               { return  nullptr; }
  int         _getpid             ()                                  { return  1; }
  int         _kill               (int, int)                          { return -1; }
  int         _getentropy         (void*, std::size_t)                { return -1; }
  void        __cxa_pure_virtual  ()                                  { }
  char*       __cxa_demangle      (const char*, char*, size_t*, int*) { return nullptr; }

  #if defined(environ)
  #undef environ
  #endif

  // Provide some patched data values.
  const char*  const __env[1U] = { nullptr };

  char** environ { nullptr };

  #if (defined(__GNUC__) && defined(__v850__))
  #else
  extern int* __errno();
  int* __errno() { return nullptr; }
  #endif

  std::uint8_t __fdlib_version;

  // Patched DSO label.
  void* __dso_handle;
}

void mcal_gcc_cxx_dummy()
{
  static_cast<void>(__env);
  static_cast<void>(environ);
}

namespace std
{
  [[noreturn]] auto __throw_out_of_range_fmt(char const*, ...) -> void { for(;;) { ; } }

  [[noreturn]] auto __throw_logic_error(const char*) -> void { for(;;) { ; } }

  [[noreturn]] auto __throw_length_error(const char*) -> void { for(;;) { ; } }

  [[noreturn]] auto __throw_bad_alloc() -> void { for(;;) { ; } }

  [[noreturn]] auto __throw_bad_function_call() -> void { for(;;) { ; } }

  auto _Hash_bytes(const void* ptr, std::size_t len, std::size_t seed) -> std::size_t
  {
    const auto* bytes = static_cast<const unsigned char*>(ptr);
    std::uint64_t hash = seed;

    for(std::size_t index = 0U; index < len; ++index)
    {
      hash = (hash ^ static_cast<std::size_t>(bytes[index])) * std::uint64_t(16777619U);
    }

    return static_cast<std::size_t>(hash);
  }

  #if !defined(__clang__)
  using ::fprintf;
  #endif

  using ::atexit;
}

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
