#pragma once
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace scene {
// The packaged Radiance panoramas use planar RLE and start at the zenith.
inline std::vector<float> readSky(const char* path) {
    constexpr int width = 4096, height = 2048;
    if (!path || !*path) throw std::runtime_error("Missing sky path");
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const std::streamoff size = file.tellg();
    // Worst case is one count and one value per component, plus row headers.
    if (size <= 0 || size > (8 * width + 4) * height + 65536)
        throw std::runtime_error("Cannot read sky or invalid file size");
    std::vector<unsigned char> data(size);
    if (!file.seekg(0).read(reinterpret_cast<char*>(data.data()), size))
        throw std::runtime_error("Incomplete sky file");

    std::size_t pos = 0;
    auto line = [&]() -> std::string_view {
        const auto start = pos;
        while (pos < data.size() && pos < 65536 && data[pos] != '\n') ++pos;
        if (pos >= data.size() || pos >= 65536) throw std::runtime_error("Invalid sky header");
        std::string_view s(reinterpret_cast<const char*>(data.data() + start), pos++ - start);
        if (s.ends_with('\r')) s.remove_suffix(1);
        return s;
    };
    if (line() != "#?RADIANCE") throw std::runtime_error("Expected Radiance sky");
    bool rgbe = false;
    for (auto s = line(); !s.empty(); s = line()) {
        if (s.starts_with("FORMAT=")) {
            if (rgbe || s != "FORMAT=32-bit_rle_rgbe") throw std::runtime_error("Invalid sky format");
            rgbe = true;
        }
    }
    if (!rgbe || line() != "-Y 2048 +X 4096") throw std::runtime_error("Unsupported sky layout");

    std::vector<float> rgba(width * (height / 2) * 4);
    unsigned char row[4][width];
    for (int y = 0; y < height; ++y) {
        if (data.size() - pos < 4 || data[pos] != 2 || data[pos + 1] != 2 ||
            data[pos + 2] != width / 256 || data[pos + 3] != width % 256)
            throw std::runtime_error("Invalid sky scanline");
        pos += 4;
        for (auto& channel : row) {
            for (int x = 0; x < width;) {
                if (pos == data.size()) throw std::runtime_error("Truncated sky scanline");
                const int code = data[pos++];
                const int count = code > 128 ? code - 128 : code;
                const std::size_t bytes = code > 128 ? 1 : count;
                if (!count || count > width - x || bytes > data.size() - pos)
                    throw std::runtime_error("Invalid sky RLE packet");
                if (code > 128) std::fill_n(channel + x, count, data[pos]);
                else std::copy_n(data.data() + pos, count, channel + x);
                pos += bytes;
                x += count;
            }
        }
        if (y >= height / 2) continue; // Validate both halves, upload only the sky.
        for (int x = 0; x < width; ++x) {
            const int e = row[3][x];
            const float scale = e ? std::ldexp(1.f, e - 136) : 0.f;
            float* pixel = rgba.data() + 4 * (y * width + x);
            for (int c = 0; c < 3; ++c) pixel[c] = row[c][x] * scale;
            pixel[3] = 1.f;
        }
    }
    if (pos != data.size()) throw std::runtime_error("Unexpected data after sky");
    return rgba;
}
} // namespace scene
