#include "test_support.hpp"
#include <exception>
#include <iostream>
#include <string>
#include <vector>

static std::vector<std::pair<std::string, TestFn>>& registry() { static std::vector<std::pair<std::string, TestFn>> r; return r; }
void register_test(const char* name, TestFn fn) { registry().push_back({name, fn}); }

int main() {
    int failed = 0;
    for (const auto& [name, fn] : registry()) {
        try { fn(); std::cout << "PASS " << name << "\n"; }
        catch (const std::exception& e) { ++failed; std::cerr << "FAIL " << name << ": " << e.what() << "\n"; }
    }
    std::cout << (registry().size() - failed) << "/" << registry().size() << " tests passed\n";
    return failed == 0 ? 0 : 1;
}
