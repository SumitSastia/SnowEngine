#pragma once

#include <cstdint>

#define DEFAULT_SHADER_ID 0U

namespace gfx {

    namespace textures {

        enum MATERIALS : uint16_t {
            
            ALBEDO    = 1U,
            NORMAL    = 1U << 1,
            METALLIC  = 1U << 2,
            ROUGHENSS = 1U << 3,
            HEIGHT    = 1U << 4
        };
    }

    namespace shaders {

        enum SHADER_IDS : uint16_t {
            
            PHONG  = 1U,
            PBR    = 13U,
            N_PBR  = 15U,
            HN_PBR = 31U
        };
    }
}