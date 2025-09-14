#ifndef BOMB_HH
#define BOMB_HH

#include <iostream>
#include <vector>
#include "window.hh"

class Bomb {
 private:
    pro2::Pt pos_;
    double t_;
    int startx_;
    
 public:
    Bomb() : pos_({0, 0}), t_(0.0), startx_(pos_.x) {}
    Bomb(pro2::Pt pos, int t) : pos_(pos), t_(t), startx_(pos_.x) {}

    pro2::Rect get_rect() const;

    void paint(pro2::Window& window) const;
    void update(pro2::Window& window);

    pro2::Pt pos() const {return pos_; }
    void set_pos(const pro2::Pt& pos) { pos_ = pos; }


 private:
    static const std::vector<std::vector<int>> bomb_sprite_;


};

#endif