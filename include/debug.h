#pragma once

#ifdef BUILD_TYPE_DEBUG
static constexpr bool DEBUG_MODE = true;
#else
static constexpr bool DEBUG_MODE = false;
#endif