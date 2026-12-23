// SPDX-License-Identifier: GPL-3.0-only
#include "../../launcher/flower/BloomProfile.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
int main() {
    using namespace Bloom;
    const auto p = recommend(Mode::Competitive, 16384, 10000);
    assert(p.valid() && p.maxMiB == 3072 && p.minMiB == 512 && p.renderDistance == 8);
    assert(recommend(Mode::Balanced, 16384, 10000).maxMiB == 4096);
    assert(recommend(Mode::MaximumFps, 16384, 10000).renderDistance == 6);
    assert(!recommend(Mode::Balanced, 4096, 2048).valid());
    assert(!recommend(Mode::Competitive, 0, 0).valid());
    assert(!recommend(Mode::Competitive, 16384, 2048).valid());
    for (unsigned total=0;total<=32768;total+=256) for(unsigned free=0;free<=total;free+=256) {
        auto x=recommend(Mode::Balanced,total,free);
        assert(x.maxMiB>=0);
        assert(x.maxMiB<=4096);
        assert(static_cast<unsigned>(x.maxMiB)<=total/2);
        if(x.valid()) { assert(total>=static_cast<unsigned>(x.maxMiB)+4096); assert(free>=static_cast<unsigned>(x.maxMiB)+1536); }
    }
    assert(suggestedMode(4, 16384, 10000) == Mode::MaximumFps);
    assert(suggestedMode(8, 16384, 10000) == Mode::Competitive);
    assert(suggestedMode(16, 16384, 10000) == Mode::Balanced);
    assert(suggestedMode(16, 8192, 2500) == Mode::Competitive);
    assert(rewriteOptions("entityShadows:true\n", p).bytes == "entityShadows:false\n");
    assert(rewriteOptions("entityShadows:false\n", recommend(Mode::Balanced, 16384, 10000)).bytes == "entityShadows:true\n");
    const auto r = rewriteOptions("version:123\r\nrenderDistance:24\r\nunknown:a:b\nparticles:0\nentityDistanceScaling:1.0", p);
    assert(r.changed == 3);
    assert(r.bytes == "version:123\r\nrenderDistance:8\r\nunknown:a:b\nparticles:1\nentityDistanceScaling:0.75");
    assert(rewriteOptions(r.bytes,p).changed == 0);
    assert(rewriteOptions("unknown:yes\n\n",p).bytes == "unknown:yes\n\n");
    assert(rewriteOptions("",p).bytes.empty());
    assert(rewriteOptions("renderDistanceBackup:30\nrenderDistance\n",p).changed==0);
    std::cout << "Bloom memory budgets and lossless option transforms passed.\n";
}
