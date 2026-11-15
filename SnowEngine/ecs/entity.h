#pragma once

#include <cstdint>

struct Entity {

    uint32_t index;
    uint32_t version;

    Entity(
        uint32_t index   = 0U,
        uint32_t version = 0U
    ):
        index(index),
        version(version) {
    }
};