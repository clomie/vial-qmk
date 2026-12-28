// Copyright 2026 clomie
// SPDX-License-Identifier: GPL-2.0-or-later

// 左手と右手のキーは同じ行ピンと列ピンにつながっていて、ダイオードの向きだけが逆である。
// QMK 標準の matrix.c は片方の向きしか読まないため、向きを変えて 2 回読む。
//
// - 左手 (マトリクスの 0〜4 行目): カソードが行側にある。行を Low にして列を読む
// - 右手 (マトリクスの 5〜9 行目): カソードが列側にある。列を Low にして行を読む

#include <string.h>

#include "atomic_util.h"
#include "gpio.h"
#include "matrix.h"

#define ROW_PINS_COUNT 5
#define RIGHT_ROW_OFFSET ROW_PINS_COUNT

_Static_assert(MATRIX_ROWS == ROW_PINS_COUNT * 2, "MATRIX_ROWS must be twice the number of row pins");

static const pin_t row_pins[ROW_PINS_COUNT] = {D4, C6, D7, E6, B4};
static const pin_t col_pins[MATRIX_COLS]    = {F4, F5, F6, F7, B1, B3, B2, B6};

static void select_pin(pin_t pin) {
    ATOMIC_BLOCK_FORCEON {
        gpio_set_pin_output(pin);
        gpio_write_pin_low(pin);
    }
}

static void unselect_pin(pin_t pin) {
    ATOMIC_BLOCK_FORCEON {
        gpio_set_pin_input_high(pin);
    }
}

static void read_left_hand(matrix_row_t current_matrix[]) {
    for (uint8_t row = 0; row < ROW_PINS_COUNT; row++) {
        matrix_row_t value = 0;

        select_pin(row_pins[row]);
        matrix_output_select_delay();
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if (!gpio_read_pin(col_pins[col])) {
                value |= MATRIX_ROW_SHIFTER << col;
            }
        }
        unselect_pin(row_pins[row]);
        matrix_output_unselect_delay(row, value != 0);

        current_matrix[row] = value;
    }
}

static void read_right_hand(matrix_row_t current_matrix[]) {
    for (uint8_t col = 0; col < MATRIX_COLS; col++) {
        bool key_pressed = false;

        select_pin(col_pins[col]);
        matrix_output_select_delay();
        for (uint8_t row = 0; row < ROW_PINS_COUNT; row++) {
            if (!gpio_read_pin(row_pins[row])) {
                current_matrix[RIGHT_ROW_OFFSET + row] |= MATRIX_ROW_SHIFTER << col;
                key_pressed = true;
            }
        }
        unselect_pin(col_pins[col]);
        matrix_output_unselect_delay(col, key_pressed);
    }
}

void matrix_init_custom(void) {
    for (uint8_t row = 0; row < ROW_PINS_COUNT; row++) {
        unselect_pin(row_pins[row]);
    }
    for (uint8_t col = 0; col < MATRIX_COLS; col++) {
        unselect_pin(col_pins[col]);
    }
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    matrix_row_t new_matrix[MATRIX_ROWS] = {0};

    read_left_hand(new_matrix);
    read_right_hand(new_matrix);

    bool changed = memcmp(current_matrix, new_matrix, sizeof(new_matrix)) != 0;
    if (changed) {
        memcpy(current_matrix, new_matrix, sizeof(new_matrix));
    }
    return changed;
}
