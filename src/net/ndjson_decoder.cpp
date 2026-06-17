#include "net/ndjson_decoder.hpp"

namespace kindlelichess::net {

bool is_valid_utf8(const std::string& s) {
    int remaining = 0;
    for (unsigned char c : s) {
        if (remaining == 0) {
            if ((c >> 7) == 0) continue;
            if ((c >> 5) == 0b110) remaining = 1;
            else if ((c >> 4) == 0b1110) remaining = 2;
            else if ((c >> 3) == 0b11110) remaining = 3;
            else return false;
        } else {
            if ((c >> 6) != 0b10) return false;
            --remaining;
        }
    }
    return remaining == 0;
}

NdjsonDecoder::NdjsonDecoder(std::size_t line_limit, std::size_t buffer_limit)
    : line_limit_(line_limit), buffer_limit_(buffer_limit) {}

void NdjsonDecoder::reset() { buffer_.clear(); error_ = Error::None; }

bool NdjsonDecoder::validate_line(const std::string& line) {
    if (line.size() > line_limit_) { error_ = Error::LineTooLarge; return false; }
    if (!is_valid_utf8(line)) { error_ = Error::InvalidUtf8; return false; }
    return true;
}

bool NdjsonDecoder::feed(const std::string& chunk, std::vector<std::string>& lines) {
    if (error_ != Error::None) return false;
    buffer_ += chunk;
    if (buffer_.size() > buffer_limit_) { error_ = Error::BufferTooLarge; return false; }
    std::size_t pos = 0;
    while ((pos = buffer_.find('\n')) != std::string::npos) {
        std::string line = buffer_.substr(0, pos);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        buffer_.erase(0, pos + 1);
        if (line.empty()) continue;
        if (!validate_line(line)) return false;
        lines.push_back(line);
    }
    if (buffer_.size() > line_limit_) { error_ = Error::LineTooLarge; return false; }
    return true;
}

} // namespace kindlelichess::net
