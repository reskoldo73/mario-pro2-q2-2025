#include "candy.hh"
#include "utils.hh"
#include <cmath>
using namespace std;
using namespace pro2;

const int _ = -1;

const int p = 0xffa3b1; //pink
const int v = 0xd3f9bc; //lime
const int a = 0xfff9bd; //lemon

// clang-format off

const vector<vector<int>> Candy::candy_sprite_ = { //11*10
    {_, _, p, _, _, _, _, _, _, _, _},
    {_, p, v, _, _, _, _, _, _, _, _},
    {p, a, p, _, p, p, v, _, _, _, _},
    {_, _, _, p, p, a, p, p, _, _, _},
    {_, _, p, p, v, p, p, a, p, _, _},
    {_, _, p, a, p, p, v, p, p, _, _},
    {_, _, _, p, p, a, p, p, _, _, _},
    {_, _, _, _, v, p, p, _, p, a, p},
    {_, _, _, _, _, _, _, _, v, p, _},
    {_, _, _, _, _, _, _, _, p, _, _},
};

// clang-format on

pro2::Rect Candy::get_rect() const {
    return Rect(pos_.x, pos_.x + 11, pos_.y, pos_.y * 10);
}

void Candy::update(pro2::Window& window) {
    t_+=0.015;
    int amplitude = 60;
    pos_.x = startx_ - int(amplitude*cos(t_));
}

void Candy::paint(pro2::Window& window) const {
    Pt top_left = {pos_.x - 11/2, pos_.y - 10};
    bool inverted = int(t_)%6 < 3;
    paint_sprite(window, top_left, candy_sprite_, inverted);
}