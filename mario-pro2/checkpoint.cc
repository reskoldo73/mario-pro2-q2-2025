#include "checkpoint.hh"
#include "utils.hh"

using namespace std;
using namespace pro2;

const int _ = -1;
const int k = pro2::black;
const int w = 0xaaaaaa; //gray
const int s = pro2::white; //white


//clang format off

const vector<vector<int>> Checkpoint::floppy_disk_sprite_ = {
    {k, w, w, w, w, w, w, w, w, k, _, _},
    {k, w, w, w, w, w, k, k, w, k, k, _},
    {k, w, w, w, w, w, k, k, w, k, k, k},
    {k, w, w, w, w, w, w, w, w, k, k, k},
    {k, k, k, k, k, k, k, k, k, k, k, k},
    {k, k, s, s, s, s, s, s, k, k, k, k},
    {k, k, s, s, s, s, s, s, k, k, k, k},
    {k, k, s, s, s, s, s, s, k, k, k, k},
    {k, k, s, s, s, s, s, s, k, k, k, k},
    {k, k, s, s, s, s, s, s, k, k, k, k},
    {k, k, s, s, s, s, s, s, k, k, k, k},
    {k, k, k, k, k, k, k, k, k, k, k, k},
    {k, k, k, k, k, k, k, k, k, k, k, k},
    {k, k, k, k, k, k, k, k, k, k, k, k},
    {k, k, k, k, k, k, k, k, k, k, k, k},
    {k, k, k, k, k, k, k, k, k, k, k, k}
};


//clang format on

pro2::Rect Checkpoint::get_rect() const {
    return Rect(pos_.x, pos_.x + 12, pos_.y, pos_.y + 16);
}

void Checkpoint::paint(pro2::Window& window) const {
    Pt top_left = {pos_.x - 9/2, pos_.y - 13/2};
    paint_sprite(window, top_left, floppy_disk_sprite_, false);
}