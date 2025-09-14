#ifndef STOPLIGHT_HH
#define STOPLIGHT_HH

#include <iostream>
#include <vector>
#include "window.hh"

class Stoplight {
 private:
    pro2::Pt pos_;
    int color_ = 1; //0 = green, 1 = yellow, 2 = red
    double t_ = 0.0; //time
    int starty_ = pos_.y;

 public:
    Stoplight() : pos_({0, 0}) {}
    Stoplight(pro2::Pt pos, double t) : pos_(pos), t_(t) {}

    pro2::Rect get_rect() const;

    void paint(pro2::Window& window) const;
    void update(pro2::Window& window);

    pro2::Pt pos() const { return pos_; }
    void set_pos(const pro2::Pt& pos) { pos_ = pos; }

    int color() const { return color_; }


 private:
    static const std::vector<std::vector<int>> stoplight_sprite_green_;
    static const std::vector<std::vector<int>> stoplight_sprite_yellow_;
    static const std::vector<std::vector<int>> stoplight_sprite_red_;
};

#endif

