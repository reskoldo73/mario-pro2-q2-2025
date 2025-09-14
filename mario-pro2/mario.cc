#include "mario.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

const int _ = -1;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = 0x8d573c;
const int z = 0xffffff;

const int p = 0xffa3b1; //pink
const int v = 0xd3f9bc; //lime
const int a = 0xfff9bd; //lemon


// clang-format off

const vector<vector<int>> Mario::heart_sprite_ = { //6*7
    {_, r, _, _, _, r, _},
    {r, r, r, _, r, r, r},
    {r, r, r, r, r, r, r},
    {_, r, r, r, r, r, _},
    {_, _, r, r, r, _, _},
    {_, _, _, r, _, _, _},
};

const vector<vector<int>> Mario::mini_candy_sprite_ = { //6*7
    {p, _, _, a, _, _, p},
    {p, a, p, v, p, a, p},
    {p, v, p, a, p, v, p},
    {p, a, p, v, p, a, p},
    {p, v, p, a, p, v, p},
    {p, _, _, v, _, _, p},
};

const vector<vector<int>> Mario::mario_sprite_normal_ = { //12*15
    {_, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, r, r, b, r, r, r, _, _, _, _},
    {_, r, r, r, b, r, r, b, r, r, r, _},
    {r, r, r, r, b, b, b, b, r, r, r, r},
    {g, g, r, b, y, b, b, y, b, r, g, g},
    {g, g, g, b, b, b, b, b, b, g, g, g},
    {g, g, b, b, b, b, b, b, b, b, g, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
};
// clang-format on

pro2::Rect Mario::get_rect() const {
    return pro2::Rect(pos_.x, pos_.x + 12, pos_.y, pos_.y + 15);
}

pro2::Rect Mario::get_rect_extra(int extra) const {
    return pro2::Rect(pos_.x - extra, pos_.x + 12 + extra, pos_.y - extra, pos_.y + 15 + extra);
}

void Mario::add_count(bool red) {
    if(red) ++red_stoplightcount_;
    else ++green_stoplightccount_;
}

int Mario::count(bool red) {
    if(red) return red_stoplightcount_;
    else return green_stoplightccount_;
}

void Mario::paint(pro2::Window& window) {
    if(hurt_) {
        ++hurt_time_;
        if(hurt_time_ % 8 < 4) return;
        if(hurt_time_ > 48) {
            hurt_time_ = 0;
            hurt_ = false;
        }
    }
    const Pt top_left = {pos_.x - 6, pos_.y - 15};
    paint_sprite(window, top_left, mario_sprite_normal_, looking_left_);

    Pt cam = window.camera_center();
    int win_width = window.width();
    int win_height = window.height();

    int x0 = cam.x - win_width/2 + 10;
    int y0 = cam.y - win_height / 2 + 10;
    for(int i = 0; i < lives_; ++i) {
        Pt pos = {x0 + i * 20, y0};
        paint_sprite(window, pos, heart_sprite_, false);
    }

    int x1 = cam.x + win_width/2 - 10;
    int y1 = cam.y - win_height/2 + 10;
    for(int i = 0; i < candy_count_; ++i) {
        Pt pos = {x1 - i*20, y1};
        paint_sprite(window, pos, mini_candy_sprite_, false);
    }
}

void Mario::apply_physics_() {
    if (grounded_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    // Always falling to check if we aren't grounded
    // If we are, we will return to the same spot

    const int gravity = 1;  // gravity = 1 pixel / frame_time^2
    speed_.y += gravity;

    if (accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

void Mario::jump() {
    if (grounded_) {
        accel_.y = -6;
        grounded_ = false;
        accel_time_ = 2;
    }
}

//added some key controls in order to make it more comfortable

void Mario::update(pro2::Window& window, const vector<Platform>& platforms) {
    last_pos_ = pos_;
    if (window.is_key_down(Keys::Up) or window.is_key_down(Keys::Space) or window.is_key_down('W')) {
        jump();
    }

    // Velocitat horitzontal
    //more candy equals more horizontal speed
    speed_.x = 0; 
    if (window.is_key_down(Keys::Left) or window.is_key_down('A')) {
        speed_.x = -4 - 0.3*candy_count_;
    } else if (window.is_key_down(Keys::Right) or window.is_key_down('D')) {
        speed_.x = 4 + 0.3*candy_count_;
    }
    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }

    // Apply acceleration and speed
    apply_physics_();

    // Check position
    set_grounded(false);

    for (const Platform& platform : platforms) {
        if (platform.has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y(platform.top());
        }
    }
}