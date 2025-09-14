#ifndef CHECKPOINT_HH
#define CHECKPOINT_HH

#include <iostream>
#include <vector>
#include "window.hh"

class Checkpoint {
 private:
    pro2::Pt pos_;
    static const std::vector<std::vector<int>> floppy_disk_sprite_;
 public:
    Checkpoint() : pos_({0, 0}) {}
    Checkpoint(pro2::Pt pos) : pos_(pos) {}

    pro2::Rect get_rect() const;

    void paint(pro2::Window& window) const;

    pro2::Pt pos() const {
        return pos_;
    }
    
};

#endif