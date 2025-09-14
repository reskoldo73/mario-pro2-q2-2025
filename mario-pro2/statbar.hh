#ifndef STATBAR_HH
#define STATBAR_HH

#include <iostream>
#include <vector>
#include "window.hh"




class Bar {
 private:
    std::vector<int> bar_; //0 = empty, -1 = red, 1 = green
 public:
    Bar() : bar_() {}
    Bar(int n) : bar_(n, 0) {}

    void add(bool red);

    void paint(pro2::Window& window) const;

    int mid() const;

 private:
   static const std::vector<std::vector<int>> empty_bar_sprite_;
   static const std::vector<std::vector<int>> green_bar_sprite_;
   static const std::vector<std::vector<int>> red_bar_sprite_;
};


#endif