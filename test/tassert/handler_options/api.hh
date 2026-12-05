#pragma once
#ifndef CCC_TEST_TASSERT_HANDLER_OPTIONS_API_HH
#define CCC_TEST_TASSERT_HANDLER_OPTIONS_API_HH

#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <type_traits>

#if defined(TEST_IMPORT_ALL)
import ccc;
#elif defined(TEST_IMPORT_TASSERT)
import ccc.tassert;
#else
#include "ccc/tassert.hh"
#endif

inline constexpr ccc::tassert_tag active{"active"};
inline constexpr ccc::tassert_tag disabled{"disabled"};

#endif  // !CCC_TEST_TASSERT_HANDLER_OPTIONS_API_HH
