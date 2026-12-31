// Run with zsh native.zsh from the native directory.
#include "src/People.h"
#include <cstdio>
#include <limits>

using namespace scene;
using people::Pose;

int main() {
    Mesh mesh;
    std::vector<Vertex> first;
    size_t count=0, moving=0, total=0, smallest=std::numeric_limits<size_t>::max(), largest=0;
    for (Pose pose : {Pose::Walk,Pose::Rest,Pose::Seat,Pose::Dance}) {
        for (int id=0; id<100; ++id) {
            float excursion=0;
            for (int frame=0; frame<40; ++frame) {
                mesh.v.clear();
                people::draw(mesh,{},id*.1f,id,id*.215f+frame*.21f,pose);
                auto fail=[&](const char* reason) {
                    std::fprintf(stderr,"FAIL pose %d, id %d, frame %d: %s\n",int(pose),id,frame,reason);
                    return 1;
                };
                if (mesh.v.empty() || mesh.v.size()%3) return fail("empty or incomplete mesh");
                if (!frame) first=mesh.v;
                if (mesh.v.size()!=first.size()) return fail("triangle count changed during motion");
                float low=3, high=0;
                for (size_t i=0; i<mesh.v.size(); ++i) {
                    const auto& v=mesh.v[i];
                    if (!std::isfinite(v.p.x) || !std::isfinite(v.p.y) || !std::isfinite(v.p.z)
                        || !std::isfinite(v.glow) || !(std::abs(length(v.n)-1)<.001f))
                        return fail("invalid vertex or non-unit normal");
                    low=std::min(low,v.p.y);
                    high=std::max(high,v.p.y);
                    V d=v.p-first[i].p;
                    excursion=std::max(excursion,dot(d,d));
                }
                if (std::abs(low)>.001f) return fail("ground contact outside 1 mm tolerance");
                if (high<(pose==Pose::Seat ? 1.1f : 1.4f) || high>2.7f)
                    return fail("unexpected vertical extent");
                size_t triangles=mesh.v.size()/3;
                smallest=std::min(smallest,triangles);
                largest=std::max(largest,triangles);
                total+=triangles;
                ++count;
            }
            if (pose==Pose::Walk || pose==Pose::Dance) {
                if (excursion<.08f*.08f) {
                    std::fprintf(stderr,"FAIL pose %d, id %d: less than 8 cm of motion\n",int(pose),id);
                    return 1;
                }
                ++moving;
            }
        }
    }
    std::printf("%zu pose samples, %zu motion sequences, triangles min %zu avg %.1f max %zu\n",
                count,moving,smallest,double(total)/count,largest);
}
