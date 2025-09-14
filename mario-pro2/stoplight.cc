#include "stoplight.hh"
#include "utils.hh"
#include <cmath>
using namespace std;
using namespace pro2;

const int _ = -1;
const int r = pro2::red;
const int y = pro2::yellow;
const int h = pro2::black;
const int l = pro2::green; //green
const int z = pro2::white; //white


// clang-format off
const vector<vector<int>> Stoplight::stoplight_sprite_green_ = {
    {_, _, _, h, h, h, h, h, h, h, h, _, _, _},
    {_, _, h, h, z, z, z, z, z, z, h, h, _, _},
    {_, h, h, h, z, z, h, h, z, z, h, h, h, _},
    {_, h, h, h, z, h, h, h, h, z, h, h, h, _},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {h, h, h, h, z, z, z, z, z, z, h, h, h, h},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {h, h, h, h, z, h, h, h, h, z, h, h, h, h},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {h, h, h, h, z, z, z, z, z, z, h, h, h, h},
    {h, h, h, h, z, z, l, l, z, z, h, h, h, h},
    {_, h, h, h, l, l, l, l, l, z, h, h, h, _},
    {_, h, h, h, z, z, l, l, z, z, h, h, h, _},
    {_, _, h, h, z, z, z, z, z, z, h, h, _, _},
    {_, _, _, h, h, h, h, h, h, h, h, _, _, _},
};

const vector<vector<int>> Stoplight::stoplight_sprite_yellow_ = {
    {_, _, _, h, h, h, h, h, h, h, h, _, _, _},
    {_, _, h, h, z, z, z, z, z, z, h, h, _, _},
    {_, h, h, h, z, z, h, h, z, z, h, h, h, _},
    {_, h, h, h, z, h, h, h, h, z, h, h, h, _},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {h, h, h, h, z, z, z, z, z, z, h, h, h, h},
    {h, h, h, h, z, z, y, y, z, z, h, h, h, h},
    {h, h, h, h, z, y, y, y, y, z, h, h, h, h},
    {h, h, h, h, z, z, y, y, z, z, h, h, h, h},
    {h, h, h, h, z, z, z, z, z, z, h, h, h, h},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {_, h, h, h, z, h, h, h, h, z, h, h, h, _},
    {_, h, h, h, z, z, h, h, z, z, h, h, h, _},
    {_, _, h, h, z, z, z, z, z, z, h, h, _, _},
    {_, _, _, h, h, h, h, h, h, h, h, _, _, _},
};


const vector<vector<int>> Stoplight::stoplight_sprite_red_ = {
    {_, _, _, h, h, h, h, h, h, h, h, _, _, _},
    {_, _, h, h, z, z, z, z, z, z, h, h, _, _},
    {_, h, h, h, z, z, r, r, z, z, h, h, h, _},
    {_, h, h, h, z, r, r, r, r, z, h, h, h, _},
    {h, h, h, h, z, z, r, r, z, z, h, h, h, h},
    {h, h, h, h, z, z, z, z, z, z, h, h, h, h},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {h, h, h, h, z, h, h, h, h, z, h, h, h, h},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {h, h, h, h, z, z, z, z, z, z, h, h, h, h},
    {h, h, h, h, z, z, h, h, z, z, h, h, h, h},
    {_, h, h, h, z, h, h, h, h, z, h, h, h, _},
    {_, h, h, h, z, z, h, h, z, z, h, h, h, _},
    {_, _, h, h, z, z, z, z, z, z, h, h, _, _},
    {_, _, _, h, h, h, h, h, h, h, h, _, _, _},

};



// clang-format on

pro2::Rect Stoplight::get_rect() const {
    return Rect(pos_.x, pos_.x + 14, pos_.y, pos_.y + 15);
}


/**
 * @brief updates the position of the stoplights (a sinusoidal vertical movement) and changes the color if needed
 */
void Stoplight::update(pro2::Window& window) {
    t_ += 0.05;
    int amplitude = 10;
    pos_.y = starty_ - int(amplitude * sin(t_));

    double s = sin(t_);
    if (s > 0.5)
        color_ = 0; // green
    else if (s < -0.5)
        color_ = 2; // red
    else
        color_ = 1; // yellow
}

/**
 * @brief paints the stoplight depending on its color
 */
void Stoplight::paint(pro2::Window& window) const {
    const std::vector<std::vector<int>>* sprite = nullptr;
    if(color_ == 0) 
        sprite = &stoplight_sprite_green_;
    else if (color_ == 1) 
        sprite = &stoplight_sprite_yellow_;
    else
        sprite = &stoplight_sprite_red_;
    
    Pt top_left = {pos_.x - int((*sprite)[0].size())/2,
                   pos_.y - int(sprite->size())};
    paint_sprite(window, top_left, *sprite, false);
}

