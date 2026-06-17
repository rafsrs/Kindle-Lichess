#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#define CHECK_TRUE(expr) do { if (!(expr)) throw std::runtime_error(std::string("CHECK_TRUE failed: ") + #expr); } while(0)
#define CHECK_EQ(a,b) do { auto _a=(a); auto _b=(b); if (!(_a == _b)) { std::cerr << "CHECK_EQ failed: " << #a << "=" << _a << " " << #b << "=" << _b << "\n"; throw std::runtime_error("CHECK_EQ failed"); } } while(0)
using TestFn = void(*)();
void register_test(const char* name, TestFn fn);
struct TestRegistrar { TestRegistrar(const char* name, TestFn fn) { register_test(name, fn); } };
#define TEST_CASE(name) static void name(); static TestRegistrar reg_##name(#name, name); static void name()
