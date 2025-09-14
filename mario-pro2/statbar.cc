#include "statbar.hh"
#include "utils.hh"
#include <cmath>
using namespace std;
using namespace pro2;

const int k = pro2::black;
const int g = pro2::green;
const int r = pro2::red;
const int _ = -1;

// clang-format off
const vector<vector<int>> Bar::empty_bar_sprite_ = {
    {k, k, k, k, k, k, k, k, k, k, k},
    {k, _, _, _, _, _, _, _, _, _, k},
    {k, _, _, _, _, _, _, _, _, _, k},
    {k, _, _, _, _, _, _, _, _, _, k},
    {k, _, _, _, _, _, _, _, _, _, k},
    {k, _, _, _, _, _, _, _, _, _, k},
    {k, k, k, k, k, k, k, k, k, k, k},
};

const vector<vector<int>> Bar::green_bar_sprite_ = {
    {k, k, k, k, k, k, k, k, k, k, k},
    {k, g, g, g, g, g, g, g, g, g, k},
    {k, g, g, g, g, g, g, g, g, g, k},
    {k, g, g, g, g, g, g, g, g, g, k},
    {k, g, g, g, g, g, g, g, g, g, k},
    {k, g, g, g, g, g, g, g, g, g, k},
    {k, k, k, k, k, k, k, k, k, k, k},
};

const vector<vector<int>> Bar::red_bar_sprite_ = {
    {k, k, k, k, k, k, k, k, k, k, k},
    {k, r, r, r, r, r, r, r, r, r, k},
    {k, r, r, r, r, r, r, r, r, r, k},
    {k, r, r, r, r, r, r, r, r, r, k},
    {k, r, r, r, r, r, r, r, r, r, k},
    {k, r, r, r, r, r, r, r, r, r, k},
    {k, k, k, k, k, k, k, k, k, k, k},
};

// clang-format on

/**
 * @brief colors the bar_ accordingly
 */
void Bar::add(bool red) {
    int size = bar_.size();
    if(red) {
        for(int i = size - 1; i >= 0; --i) {
            if(bar_[i] != -1) {
                bar_[i] = -1;
                return;
            }
        }
    }
    else {
        for(int i = 0; i < size; ++i) {
            if(bar_[i] != 1) {
                bar_[i] = 1;
                return;
            }
        }
    }

}
/**
 * @brief returns the middle value of the bar_
 */
int Bar::mid() const {
    int size = bar_.size() / 2;
    return bar_[size];
}

void Bar::paint(pro2::Window& window) const {
    const int SPRITE_W = 11;
    const int SPRITE_H = 7;
    int bar_pixel_width = SPRITE_W * bar_.size();
    int win_width = window.width();

    pro2::Pt cam = window.camera_center();

    // Center the bar horizontally at the top
    int x0 = cam.x - win_width / 2 + (win_width - bar_pixel_width) / 2;
    int y0 = cam.y - window.height() / 2 + 10;


    for (int i = 0; i < bar_.size(); ++i) {
        const std::vector<std::vector<int>> *sprite = nullptr;
        if(bar_[i] == 0) sprite = &empty_bar_sprite_;
        else if(bar_[i] == -1) sprite = &red_bar_sprite_;
        else sprite = &green_bar_sprite_;

        Pt pos = {x0 + i * SPRITE_W, y0};
        paint_sprite(window, pos, *sprite, false);
    }
}