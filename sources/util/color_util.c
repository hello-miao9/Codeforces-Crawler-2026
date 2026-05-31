//
// Created by usermm on 2026/5/1.
//

#include "color_util.h"

#include "color_util.h"

const char* get_rating_color(int rating) {
    if (rating < 1200) return "dimgray";
    if (rating < 1400) return "forestgreen";
    if (rating < 1600) return "teal";
    if (rating < 1900) return "royalblue";
    if (rating < 2100) return "darkorchid";
    if (rating < 2400) return "darkorange";
    return "crimson";
}