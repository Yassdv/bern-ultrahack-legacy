#pragma once

// A tiny test runner: TEST("name") { CHECK(...); } and a main that runs them all.
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace check {
    struct Case {
        const char* name;
        std::function<void()> body;
    };

    inline std::vector<Case>& cases() {
        static std::vector<Case> list;
        return list;
    }

    inline int& failures() {
        static int count = 0;
        return count;
    }

    struct Register {
        Register(const char* name, std::function<void()> body) { cases().push_back({ name, std::move(body) }); }
    };

    inline void fail(const char* expr, const char* file, int line) {
        ++failures();
        std::printf("  FAILED %s:%d: %s\n", file, line, expr);
    }
}

#define CHECK_CAT2(a, b) a##b
#define CHECK_CAT(a, b) CHECK_CAT2(a, b)
#define TEST(name)                                                                                                     \
    static void CHECK_CAT(test_, __LINE__)();                                                                          \
    static check::Register CHECK_CAT(reg_, __LINE__)(name, CHECK_CAT(test_, __LINE__));                                \
    static void CHECK_CAT(test_, __LINE__)()
#define CHECK(expr) ((expr) ? (void) 0 : check::fail(#expr, __FILE__, __LINE__))
