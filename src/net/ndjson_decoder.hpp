#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace kindlelichess::net {

class NdjsonDecoder {
public:
    enum class Error { None, LineTooLarge, BufferTooLarge, InvalidUtf8 };
    explicit NdjsonDecoder(std::size_t line_limit = 256 * 1024, std::size_t buffer_limit = 512 * 1024);
    bool feed(const std::string& chunk, std::vector<std::string>& lines);
    Error error() const { return error_; }
    const std::string& buffered() const { return buffer_; }
    void reset();
private:
    std::size_t line_limit_;
    std::size_t buffer_limit_;
    std::string buffer_;
    Error error_ = Error::None;
    bool validate_line(const std::string& line);
};

bool is_valid_utf8(const std::string& s);

} // namespace kindlelichess::net
