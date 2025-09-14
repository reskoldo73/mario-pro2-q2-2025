#include "bomb.hh"
#include "utils.hh"
#include <cmath>
using namespace std;
using namespace pro2;

const int _ = -1;
const int r = pro2::red;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa; //gray

const int z = pro2::white; //white
const int o = 0xff7e00; //orange

// clang-format off
const vector<vector<int>> Bomb::bomb_sprite_ = { //9*13
    {r, o, y,_,  _, _, _, _, _},
    {_, r, o, z, z, _, _, _, _},
    {_, _, _, h, z, h, _, _, _},
    {_, _, h, h, h, h, h, _, _},
    {_, _, h, h, h, h, h, _, _},
    {_, h, h, h, h, g, h, h, _},
    {h, h, h, h, h, g, g, h, h},
    {h, h, h, h, h, h, g, h, h},
    {h, h, h, h, h, h, h, h, h},
    {h, h, h, h, h, h, h, h, h},
    {h, h, h, h, h, h, h, h, h},
    {_, h, h, h, h, h, h, h, _},
    {_, _, h, h, h, h, h, _, _},
};

// clang-format on

pro2::Rect Bomb::get_rect() const {
    return Rect(pos_.x, pos_.x + 9, pos_.y, pos_.y + 13);
}


void Bomb::update(pro2::Window& window) {
    t_+= 0.015;
    int amplitude = 60;
    pos_.x = startx_ + int(amplitude*cos(t_));
}

void Bomb::paint(pro2::Window& window) const {
    Pt top_left = {pos_.x - 9/2, pos_.y - 13};
    bool inverted = int(t_)%6 >= 3;
    paint_sprite(window, top_left, bomb_sprite_, inverted);
}

