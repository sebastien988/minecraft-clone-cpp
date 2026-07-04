#include "Block.hpp"

#include <array>
#include <cstddef>

namespace {

// Table indexed by BlockId. Kept in the same order as the enum.
constexpr std::array<BlockInfo, static_cast<size_t>(BlockId::Count)> kBlockTable = {{
    /* Air    */ BlockInfo{false, true,  0, 0, 0},
    /* Grass  */ BlockInfo{true,  false, 0, 1, 2},
    /* Dirt   */ BlockInfo{true,  false, 2, 2, 2},
    /* Stone  */ BlockInfo{true,  false, 3, 3, 3},
    /* Sand   */ BlockInfo{true,  false, 4, 4, 4},
    /* Wood   */ BlockInfo{true,  false, 5, 6, 5},
    /* Leaves */ BlockInfo{true,  true,  7, 7, 7},
}};

} // namespace

const BlockInfo& getBlockInfo(BlockId id) {
    const size_t idx = static_cast<size_t>(id);
    if (idx >= kBlockTable.size()) {
        return kBlockTable[0];
    }
    return kBlockTable[idx];
}
