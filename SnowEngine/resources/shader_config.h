#pragma once

#include <cstdint>

#define DEFAULT_SHADER_ID 0U

namespace gfx {

    namespace textures {

        enum TYPES : uint16_t {
            
            ALBEDO    = 1U,
            NORMAL    = 1U << 1,
            METALLIC  = 1U << 2,
            ROUGHNESS = 1U << 3,
            HEIGHT    = 1U << 4,
            AO        = 1U << 5,
            ARM_MAP   = 1U << 6
        };
    }

    namespace shaders {

        enum SHADER_IDS : uint16_t {
            
            PHONG    = 1U,
            N_PHONG  = 3U,
            HN_PHONG = 19U,
            PBR      = 13U,
            N_PBR    = 15U,
            HN_PBR   = 31U,
            AO_PBR   = 47U,
            ARM_PBR  = 67U
        };
    }

    namespace materials {

        enum TYPES : uint8_t {

            PHONG,
            PBR,
            ARM_PBR,
            COLORED
        };
    }
}