#include "check.hpp"

int main() {
    int failedCases = 0;
    for (auto& test : check::cases()) {
        int before = check::failures();
        test.body();
        bool ok = check::failures() == before;
        if (!ok) ++failedCases;
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", test.name);
    }
    std::printf("\n%zu tests, %d failed\n", check::cases().size(), failedCases);
    return failedCases == 0 ? 0 : 1;
}
