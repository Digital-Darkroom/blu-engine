#pragma once

/**
 * @brief INCLUDE TO GET ALL EVENTS
 *
 * @note Has a lot of includes only include if you need many events
 */


// PLATFORM
#include <events/impl/platform/KeyPressEvent.hpp>
#include <events/impl/platform/KeyReleaseEvent.hpp>
#include <events/impl/platform/MouseButtonEvent.hpp>
#include <events/impl/platform/MouseMoveEvent.hpp>
#include <events/impl/platform/WindowCloseEvent.hpp>
#include <events/impl/platform/WindowResizeEvent.hpp>

// CONSOLE
#include <events/impl/console/CVarValueChangeEvent.hpp>
