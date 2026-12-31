#include "Museum.h"
#include "rooms/East.h"
#include <bit>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {
using namespace scene;
namespace fs = std::filesystem;

// Same interleaved layout as the room shaders and the probe baker.
struct Packed {
    V position;
    int8_t nx, ny, nz, material;
    uint8_t r, g, b, light;
};
static_assert(sizeof(Packed) == 20 && std::endian::native == std::endian::little);

int8_t quantize(float value) {
    return static_cast<int8_t>(std::clamp(lroundf(value), -127L, 127L));
}

void writeMesh(const fs::path& path, const Mesh& mesh) {
    if (mesh.v.empty() || mesh.v.size() % 3)
        throw std::runtime_error("Incomplete triangles in " + path.string());

    std::vector<Packed> vertices;
    vertices.reserve(mesh.v.size());
    for (const auto& v : mesh.v) {
        if (!std::isfinite(length(v.p)) || !(std::abs(length(v.n) - 1) < .012f)
            || !std::isfinite(v.glow))
            throw std::runtime_error("Invalid vertex in " + path.string());
        auto c = v.color;
        vertices.push_back({v.p, quantize(v.n.x * 127), quantize(v.n.y * 127),
                            quantize(v.n.z * 127), quantize(v.glow * 4),
                            uint8_t(c >> 16), uint8_t(c >> 8), uint8_t(c), uint8_t(c >> 24)});
    }
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(vertices.data()), vertices.size() * sizeof(Packed));
    out.close();
    if (!out) throw std::runtime_error("Cannot write " + path.string());
}
}

int main(int argc, char** argv) try {
    if (argc != 2) {
        std::cerr << "Usage: export OUTPUT_DIRECTORY\n";
        return 2;
    }
    fs::path dir = argv[1];
    fs::create_directories(dir);
    museum::rooms([&](int id, const Mesh& mesh) {
        writeMesh(dir / ("room" + std::to_string(id) + ".bin"), mesh);
    });

    // The full-size model and east entrance share local coordinates.
    Mesh shell;
    miniature::buildParliament(shell);
    east::build(shell);
    writeMesh(dir / "shell.bin", shell);
    std::cout << "Exterior shell: " << shell.v.size() / 3 << " triangles\n";
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
