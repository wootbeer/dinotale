// Smooth Camera (Settings > Graphics): the picture follows the camera eased
// over two frames, so the backgrounds glide instead of jittering.
//
// The game's camera moves unevenly: starting to walk it alternates short and
// long steps (0.31, 0.16, 0.48, 0.18, 0.52 pixels a frame in 1-1), and coming
// to a stop it slows in uneven steps and then halts at once. On the N64's
// 320-pixel picture that hardly shows; drawn at high resolution the
// backgrounds visibly wiggle. The same fix as Mega Man DOS Duo's: draw each
// frame from the mean of the camera's last two positions (half a frame of
// extra lag for the picture only). A jump of more than a few tiles (a
// teleport, a new area) isn't eased.
//
// The camera object is at *(D_800F7EA0 + 0x478) (0x800F831C in levels):
// +0x00 to +0x44 is its view (left/top at +0x00, four corners, the centre at
// +0x30 and a copy at +0x3C, each x, y, z), +0x48 to +0x80 the previous
// frame's view (func_8005A824 copies it before each update), +0x84 the
// position the camera moves, +0xAC its step this frame (the background
// layers scroll by the step, not the position). A level's frame
// (func_80068D94) updates the objects, then the camera (func_8005A894), then
// the things that follow the camera, such as the background layers
// (func_8005A484), then draws. dinotale_camera_ease runs right after the
// camera update and shifts both views to the eased position;
// dinotale_camera_restore puts the game's own values back at the start of the
// next frame, so the game's logic (the camera's follow, the objects) never
// sees the eased camera. Hooks in yoshisstory.us.toml.

#include <atomic>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <string>
#include <variant>

#include "librecomp/config.hpp"

namespace {
    const std::string option_id = "smooth_camera";

    std::atomic<bool> enabled = true;

    // The x and y of each point of the current view (+0x00..+0x44) and the previous one (+0x48..+0x80).
    constexpr uint32_t current_points[] = { 0x00, 0x0C, 0x18, 0x24, 0x30, 0x3C, 0x84 };
    constexpr uint32_t previous_points[] = { 0x48, 0x54, 0x60, 0x6C, 0x78 };
    // The camera's step this frame (x, y): the background layers move by it (func_8006E444 passes it to
    // func_800504D0), so it's eased too: the real step plus the change in the shift.
    constexpr uint32_t velocity[] = { 0xAC };

    // A move bigger than this in a frame is a cut (teleport, area change), not camera motion.
    constexpr float max_eased_step = 48.0f;

    struct State {
        uint32_t camera = 0;         // the camera eased last frame (0: none)
        float real_x = 0.0f, real_y = 0.0f;    // its real position this frame
        float last_x = 0.0f, last_y = 0.0f;    // and last frame's
        float shift_x = 0.0f, shift_y = 0.0f;  // what the current view was moved by
        float prev_shift_x = 0.0f, prev_shift_y = 0.0f; // and the previous view
        bool has_last = false;
        bool applied = false;        // the views hold eased values now
    } state;

    float &f32(uint8_t *rdram, uint32_t address) {
        return *reinterpret_cast<float *>(rdram + (address - 0x80000000));
    }

    uint32_t camera_object(uint8_t *rdram) {
        const uint32_t camera = *reinterpret_cast<uint32_t *>(rdram + (0x800F8318 - 0x80000000));
        if ((camera & 0xFF800000) != 0x80000000) {
            return 0;
        }

        return camera;
    }

    float on_sprite_grid(float position) {
        return std::round(position * 4.0f) / 4.0f;
    }

    void shift_points(uint8_t *rdram, uint32_t camera, const uint32_t *points, size_t count, float dx, float dy) {
        for (size_t i = 0; i < count; i++) {
            f32(rdram, camera + points[i] + 0x0) += dx;
            f32(rdram, camera + points[i] + 0x4) += dy;
        }
    }
}

// The start of a level's frame: the game's own camera back in place.
extern "C" void dinotale_camera_restore(uint8_t *rdram) {
    if (!state.applied) {
        return;
    }

    state.applied = false;
    const uint32_t camera = camera_object(rdram);
    if (camera != state.camera) {
        state.has_last = false;
        return;
    }

    shift_points(rdram, camera, current_points, std::size(current_points), -state.shift_x, -state.shift_y);
    shift_points(rdram, camera, previous_points, std::size(previous_points), -state.prev_shift_x, -state.prev_shift_y);
    shift_points(rdram, camera, velocity, 1, state.prev_shift_x - state.shift_x, state.prev_shift_y - state.shift_y);
}

// Right after the camera's update, before what follows the camera and the drawing.
extern "C" void dinotale_camera_ease(uint8_t *rdram) {
    const uint32_t camera = camera_object(rdram);
    if ((camera == 0) || state.applied) {
        state.has_last = false;
        return;
    }

    if (camera != state.camera) {
        state.camera = camera;
        state.has_last = false;
    }

    const float x = f32(rdram, camera + 0x00);
    const float y = f32(rdram, camera + 0x04);
    if (!std::isfinite(x) || !std::isfinite(y)) {
        state.has_last = false;
        return;
    }

    float shift_x = 0.0f;
    float shift_y = 0.0f;
    if (enabled && state.has_last && (std::fabs(x - state.last_x) < max_eased_step) && (std::fabs(y - state.last_y) < max_eased_step)) {
        // The mean of this frame's position and the last: half of this frame's step back.
        shift_x = (state.last_x - x) * 0.5f;
        shift_y = (state.last_y - y) * 0.5f;
    }

    // On a quarter pixel: sprites can only be placed on one, while the background layers move by 1/32. With the camera
    // on the same grid both move by exactly the same amount; otherwise each sprite rounds at its own moment and slides
    // against the ground by up to a quarter pixel as the camera comes to rest.
    if (enabled) {
        shift_x = on_sprite_grid(x + shift_x) - x;
        shift_y = on_sprite_grid(y + shift_y) - y;
    }

    // The previous view moves with the shift it was drawn with, so the step between the two views is the eased one.
    const float prev_shift_x = state.has_last ? state.shift_x : 0.0f;
    const float prev_shift_y = state.has_last ? state.shift_y : 0.0f;
    state.last_x = x;
    state.last_y = y;
    state.has_last = true;
    state.shift_x = shift_x;
    state.shift_y = shift_y;
    state.prev_shift_x = prev_shift_x;
    state.prev_shift_y = prev_shift_y;
    if ((shift_x == 0.0f) && (shift_y == 0.0f) && (prev_shift_x == 0.0f) && (prev_shift_y == 0.0f)) {
        return;
    }

    shift_points(rdram, camera, current_points, std::size(current_points), shift_x, shift_y);
    shift_points(rdram, camera, previous_points, std::size(previous_points), prev_shift_x, prev_shift_y);
    shift_points(rdram, camera, velocity, 1, shift_x - prev_shift_x, shift_y - prev_shift_y);
    state.applied = true;
}

void dinotale_add_smooth_camera_option(recomp::config::Config &graphics) {
    graphics.add_bool_option(option_id, "Smooth Camera",
        "Draws each frame from the camera eased over two frames, so the backgrounds glide instead of wiggling "
        "when Yoshi starts walking or stops. The game's own camera is unchanged; the picture follows it half a "
        "frame later. Off: the camera as on the N64.",
        true);
    graphics.add_option_change_callback(option_id,
        [](recomp::config::ConfigValueVariant value, recomp::config::ConfigValueVariant, recomp::config::OptionChangeContext) {
            enabled = std::get<bool>(value);
        });
}
