#include "api.hh"

#if !defined(TEST_IMPORT_ALL) && !defined(TEST_IMPORT_TASSERT)
#if CCC_TASSERT_GLOBAL_HANDLER_NO_ATOMIC
static_assert(std::is_same_v<decltype(ccc::detail::tassert_current_handler), ccc::tassert_handler>);
#endif
#endif

namespace {
int recursive_count = 0;

void custom_handler(const ccc::tassert_failure_info& info) noexcept
{
    std::fputs("CUSTOM_HANDLER\n", stdout);
    std::exit(info.tag == "active" ? 42 : 90);
}

void recursive_handler(const ccc::tassert_failure_info&) noexcept
{
    ++recursive_count;
    std::fprintf(stderr, "RECURSIVE_%d\n", recursive_count);
    std::fflush(stderr);
    if (recursive_count == 1) {
        ccc::tassert<active>(false);
    }
    std::exit(43);
}
}  // namespace

int main(int argc, char** argv)
{
    const auto original = ccc::tassert_get_handler();
    if (!original || ccc::tassert_set_handler(custom_handler) != original ||
        ccc::tassert_get_handler() != custom_handler || ccc::tassert_set_handler(nullptr) != custom_handler ||
        ccc::tassert_get_handler() != original) {
        return 1;
    }

    ccc::tassert<active>(true);
    ccc::tassert<disabled>(false);

    const std::string_view mode = argc > 1 ? argv[1] : "success";
    if (mode == "default_fail") {
        ccc::tassert<active>(false);
    }
    if (mode == "custom") {
        ccc::tassert_set_handler(custom_handler);
        ccc::tassert<active>(false);
    }
    if (mode == "recursive") {
        ccc::tassert_set_handler(recursive_handler);
        ccc::tassert<active>(false);
    }
    return 0;
}
