#ifndef MARIO_HH
#define MARIO_HH

#include <iostream>
#include <vector>
#include "platform.hh"
#include "window.hh"

class Mario {
 private:
    pro2::Pt pos_, last_pos_, respawn_ = {100, 50};
    pro2::Pt speed_ = {0, 0};
    pro2::Pt accel_ = {0, 0};
    int      accel_time_ = 0;

    bool grounded_ = false;
	bool looking_left_ = false;

	void apply_physics_();

    int red_stoplightcount_ = 0;
    int green_stoplightccount_ = 0;
    int lives_ = 3;
    bool hurt_ = false;
    int hurt_time_ = 0;
    int candy_count_ = 0;



	
 public:
    Mario(pro2::Pt pos) : pos_(pos), last_pos_(pos) {}

    /**
     * @pre a valid Mario
     * @post returns the Rect where mario is
     */
    pro2::Rect get_rect() const;

    /**
     * @pre a valid Mario and a positive integer
     * @post returns the Rect where Mario is with an extra border surrounding it
     */
    pro2::Rect get_rect_extra(int extra) const;

    /**
     * @pre true
     * @post adds one to the stoplight count
     */
    void add_count(bool red);

    /**
     * @pre true
     * @post returns the stoplight count
     */
    int count(bool red);
    
    void take_live() {
        --lives_;
    }

    int lives() {
        return lives_;
    }

    void set_hurt(bool hurt) {
        hurt_ = hurt;
    }

    int candy_count() {
        return candy_count_;
    }

    void add_candy() {
        ++candy_count_;
    }

    void take_candy() {
        candy_count_-= 2;
        if(candy_count_ < 0) candy_count_ = 0;
    }

    void set_candy(int n) {
        candy_count_ = n;
        if(candy_count_ < 0) candy_count_ = 0;
    }

    void paint(pro2::Window& window);

    pro2::Pt pos() const {
        return pos_;
    }

    void set_pos(pro2::Pt pos) {
        pos_ = pos;
    }

    void set_y(int y) {
        pos_.y = y;
    }

    bool is_grounded() const {
        return grounded_;
    }

    void set_grounded(bool grounded) {
        grounded_ = grounded;
        if (grounded_) {
            speed_.y = 0;
        }
    }

    void toggle_grounded() {
        set_grounded(!grounded_);
    }
    pro2::Pt spawn() {
        return respawn_;
    }

    void set_spawn(pro2::Pt pos) {
        respawn_ = pos;
    }
    void jump();

    void update(pro2::Window& window, const std::vector<Platform>& platforms);

 private:
    static const std::vector<std::vector<int>> mario_sprite_normal_;
    static const std::vector<std::vector<int>> heart_sprite_;
    static const std::vector<std::vector<int>> mini_candy_sprite_;
};

#endif