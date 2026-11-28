/*
 * ZMK behavior for the Semoi chord engine.
 *
 * `&sm <key>` buffers Semoi chord keys and types the chord as Dubeolsik
 * keystrokes `defer-ms` after the first release. `&sm BSPC` deletes the last
 * typed syllable. Any other key press commits the pending chord first, so
 * output order matches press order. With a modifier held, or for keys outside
 * the layout, `&sm` acts like `&kp`.
 */

#define DT_DRV_COMPAT zmk_behavior_semoi

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <dt-bindings/zmk/hid_usage.h>
#include <dt-bindings/zmk/hid_usage_pages.h>
#include <dt-bindings/zmk/modifiers.h>
#include <zmk/behavior.h>
#include <zmk/event_manager.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/hid.h>

#include "semoi.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

BUILD_ASSERT(DT_NUM_INST_STATUS_OKAY(DT_DRV_COMPAT) == 1,
             "Semoi keeps a single chord buffer; define exactly one zmk,behavior-semoi node");

#define DEFER_MS DT_INST_PROP(0, defer_ms)
#define TIMEOUT_MS DT_INST_PROP(0, timeout_ms)
#define COMPLETE_COMPOSE DT_INST_PROP(0, complete_compose)

/* Set while Semoi emits keys, so its own keycode events do not commit the buffer. */
static bool emitting;

/* Chord keys pressed with a modifier held, sent as plain keys; bit = usage ID (< 64). */
static uint64_t passthrough_keys;

static void commit_work_handler(struct k_work *work);
static void timeout_work_handler(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(commit_work, commit_work_handler);
static K_WORK_DELAYABLE_DEFINE(timeout_work, timeout_work_handler);

void semoi_tap(uint16_t code) {
    uint32_t usage = ZMK_HID_USAGE(HID_USAGE_KEY, (code & 0xFF));
    if (code & SEMOI_SHIFT) {
        usage = LS(usage);
    }

    int64_t now = k_uptime_get();
    raise_zmk_keycode_state_changed_from_encoded(usage, true, now);
    raise_zmk_keycode_state_changed_from_encoded(usage, false, now);
}

static void commit(void) {
    k_work_cancel_delayable(&commit_work);
    if (!semoi_has_pending()) {
        return;
    }

    emitting = true;
    semoi_commit(COMPLETE_COMPOSE);
    emitting = false;
}

static void commit_work_handler(struct k_work *work) { commit(); }

/* A chord held past timeout-ms since its last press is abandoned, as in qmk-semoi. */
static void timeout_work_handler(struct k_work *work) { semoi_clear(); }

static bool is_plain_key(uint32_t encoded) {
    uint16_t page = ZMK_HID_USAGE_PAGE(encoded);
    return (page == 0 || page == HID_USAGE_KEY) && SELECT_MODS(encoded) == 0;
}

static int on_keymap_binding_pressed(struct zmk_behavior_binding *binding,
                                     struct zmk_behavior_binding_event event) {
    uint32_t encoded = binding->param1;
    uint16_t id = ZMK_HID_USAGE_ID(encoded);

    if (!is_plain_key(encoded) || !semoi_is_key(id)) {
        if (is_plain_key(encoded) && id == HID_USAGE_KEY_KEYBOARD_DELETE_BACKSPACE) {
            commit();
            emitting = true;
            semoi_backspace();
            emitting = false;
            return ZMK_BEHAVIOR_OPAQUE;
        }
        return raise_zmk_keycode_state_changed_from_encoded(encoded, true, event.timestamp);
    }

    if (zmk_hid_get_explicit_mods() != 0) {
        // Shortcut such as Cmd+C: send the key itself. The keycode listener commits first.
        passthrough_keys |= BIT64(id);
        return raise_zmk_keycode_state_changed_from_encoded(encoded, true, event.timestamp);
    }

    semoi_add_key(id);
    k_work_reschedule(&timeout_work, K_MSEC(TIMEOUT_MS));
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_keymap_binding_released(struct zmk_behavior_binding *binding,
                                      struct zmk_behavior_binding_event event) {
    uint32_t encoded = binding->param1;
    uint16_t id = ZMK_HID_USAGE_ID(encoded);

    if (!is_plain_key(encoded) || !semoi_is_key(id)) {
        if (is_plain_key(encoded) && id == HID_USAGE_KEY_KEYBOARD_DELETE_BACKSPACE) {
            return ZMK_BEHAVIOR_OPAQUE;
        }
        return raise_zmk_keycode_state_changed_from_encoded(encoded, false, event.timestamp);
    }

    if (passthrough_keys & BIT64(id)) {
        passthrough_keys &= ~BIT64(id);
        return raise_zmk_keycode_state_changed_from_encoded(encoded, false, event.timestamp);
    }

    // The first release starts the chord window; later releases do not extend it.
    if (semoi_has_pending()) {
        k_work_schedule(&commit_work, K_MSEC(DEFER_MS));
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_semoi_driver_api = {
    .binding_pressed = on_keymap_binding_pressed,
    .binding_released = on_keymap_binding_released,
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_semoi_driver_api);

/*
 * Runs before hid_listener because module sources link ahead of ZMK's own
 * (listeners are called in link order), so the pending chord reaches the host
 * before the key that interrupted it.
 */
static int semoi_keycode_state_changed_listener(const zmk_event_t *eh) {
    const struct zmk_keycode_state_changed *ev = as_zmk_keycode_state_changed(eh);
    if (ev == NULL || !ev->state || emitting) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    commit();
    semoi_reset_backspace();
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(behavior_semoi, semoi_keycode_state_changed_listener);
ZMK_SUBSCRIPTION(behavior_semoi, zmk_keycode_state_changed);

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
