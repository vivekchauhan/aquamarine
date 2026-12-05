#pragma once

#include <aquamarine/backend/DRM.hpp>
#include <expected>
#include <span>
#include <string_view>

namespace Aquamarine {
    // Internal helpers. TILE group IDs are only meaningful within one DRM device.
    std::optional<SDRMConnector::STileInfo> parseDRMTile(std::string_view blob);
    bool                                    hasDRMTileAggregateMode(const SDRMConnector::STileInfo& tile, std::span<const drmModeModeInfo> modes);
    // The redundancy test the distribution build uses: independent maximum
    // width and height across a connector's modes. Kept, unchanged, for
    // sessions without AQ_DRM_TILED_OUTPUTS so their behaviour does not move.
    bool hasDRMTileAggregateMaxima(const SDRMConnector::STileInfo& tile, const Hyprutils::Math::Vector2D& maxMode);
    // AQ_SPLASH_ADOPT keeps a picture by leaving the primary plane out of
    // commits, which tiled discovery and group commits cannot honour per head.
    bool shouldAdoptDRMPicture(bool adoptRequested, bool nativeTiledOutputs);
    // A connected connector whose output has no modes yet reconnects once modes
    // appear. Tiled heads are owned by their group and never reconnect alone.
    bool shouldReconnectForGainedModes(bool connected, bool hasOutput, bool outputHasModes, double maxModeWidth, bool tiledOwned);
    // Preserve the first head's preference order. An implicit modifier is only
    // retained when every head explicitly lists it; it is not a wildcard.
    std::vector<SDRMFormat> intersectDRMTileFormats(std::span<const std::vector<SDRMFormat>> heads);

    struct SDRMTileMember {
        uint64_t                     device    = 0;
        uint32_t                     connector = 0;
        SDRMConnector::STileInfo     tile;
        std::vector<drmModeModeInfo> modes;
    };

    struct SDRMTilePlacement {
        uint32_t connector = 0;
        uint32_t x = 0, y = 0, width = 0, height = 0;
    };

    struct SDRMTiledMode {
        // In the same row-major order as SDRMTilePlan::placements.
        std::vector<drmModeModeInfo> heads;
        bool                         preferred = false;
    };

    struct SDRMTilePlan {
        uint32_t                       width = 0, height = 0;
        std::vector<SDRMTilePlacement> placements;
        std::vector<SDRMTiledMode>     modes;
    };

    enum class eDRMTileError {
        INVALID_TOPOLOGY,
        DIFFERENT_DEVICE,
        NOT_SINGLE_MONITOR,
        INCOMPLETE_GROUP,
        DUPLICATE_TILE,
        NO_COMMON_MODE,
    };

    std::expected<SDRMTilePlan, eDRMTileError> planDRMTiles(std::span<const SDRMTileMember> members);
}
