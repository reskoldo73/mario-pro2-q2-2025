#include "game.hh"
using namespace pro2;



Game::Game(int width, int height)
    : mario_({width / 2, 150}),
      stoplights_{},
      platforms_{
          Platform(100, 300, 200, 211),
          Platform(0, 200, 250, 261),
          Platform(250, 400, 150, 161), 
      },
      bombs_{},
      candies_{},
      stoplight_finder_{},
      platform_finder_{},
      bomb_finder_{},
      candy_finder_{},
      checkpoint_finder_{},
      checkpoints_{},
      finished_(false),
      paused_(false),
      gameover_(false),
      gameover_frames_(0)
       {
    for (int i = 1; i < 2000; i++) {
        platforms_.push_back(Platform(250 + i * 200, 400 + i * 200, 150, 161));
        checkpoints_.push_back(Checkpoint({300 + i * 1000, 140}));
        stoplights_.push_back(Stoplight({226 + i * 200, 90}, i));
        bombs_.push_back(Bomb({120 + i * 200, 150}, i));
        candies_.push_back(Candy({120 + i * 200, 150}, i));
    }
    for(const Platform& p : platforms_) {
        platform_finder_.add(&p);
    }
    for(const Stoplight& p : stoplights_) {
        stoplight_finder_.add(&p);
    }
    for(const Bomb& p : bombs_) {
        bomb_finder_.add(&p);
    }
    for(const Candy& p : candies_) {
        candy_finder_.add(&p);
    }
    for(const Checkpoint& p : checkpoints_) {
        checkpoint_finder_.add(&p);
    }
    bar_ = Bar(7);
}

void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true;
        return;
    }
    else if(window.is_key_down('P')) {
        paused_ = not paused_;
        return;
    }
}

/**
 * @pre: the position, width and height of two objects
 * @post: true if they are touching, false otherwise
 */
bool is_touching(const pro2::Pt& a_pos, int a_w, int a_h,
                 const pro2::Pt& b_pos, int b_w, int b_h) {
    return !(a_pos.x + a_w < b_pos.x or
             a_pos.x > b_pos.x + b_w or
             a_pos.y + a_h < b_pos.y or
             a_pos.y > b_pos.y + b_h);
}


void Game::update_objects(pro2::Window& window) {
    //loads an ending screen
    if(gameover_) {
        ++gameover_frames_;
        if(gameover_frames_ > 48*2) finished_ = true;
        return;
    }
    //it's a rectangle bigger than the screen centered in mario
    pro2::Rect extra_rect = mario_.get_rect_extra(500);

    // only update platforms close to mario
    auto nearby_platforms = platform_finder_.query(extra_rect);
    std::vector<Platform> platforms_vec;
    for (const Platform* p : nearby_platforms) {
        if (p) platforms_vec.push_back(*p);
    }
    mario_.update(window, platforms_vec);

    // only update stoplights close to mario
    auto nearby_stoplights = stoplight_finder_.query(extra_rect);
    for (const Stoplight* s : nearby_stoplights) {
        if (s) {
            const_cast<Stoplight*>(s)->update(window);
            if (is_touching(mario_.pos(), 12, 15, s->pos(), 14, 15)) {
            int temp = (*s).color();
            if(temp == 0) {
                mario_.add_count(false);
                bar_.add(false);
            } 
            else if(temp == 2) {
                mario_.add_count(true);
                bar_.add(true);
            } 
            stoplight_finder_.remove(s);
        }

        } 
    }

    int mid = bar_.mid();
    if(mid == -1) {
        //only update bombs near mario
        auto nearby_bombs = bomb_finder_.query(extra_rect);
        for (const Bomb* s : nearby_bombs) {
            if (s) {
                const_cast<Bomb*>(s)->update(window);
                if(is_touching(mario_.pos(), 12, 15, s->pos(), 9, 13)) {
                    mario_.take_live();
                    mario_.set_hurt(true);
                    mario_.take_candy();
                    bomb_finder_.remove(s);
                }
            } 
        }
    }
    else if(mid == 1) {
        //only update candy near mario
        auto nearby_candy = candy_finder_.query(extra_rect);
        for(const Candy* s : nearby_candy) {
            if(s) {
                const_cast<Candy*>(s)->update(window);
                if(is_touching (mario_.pos(), 12, 15, s->pos(), 11, 10)) {
                    mario_.add_candy();
                    candy_finder_.remove(s);
                }
            }
        }
    }

    auto nearby_checkpoints = checkpoint_finder_.query(extra_rect);
    for(const Checkpoint* s : nearby_checkpoints) {
        if(s) {
            if(is_touching(mario_.pos(), 12, 15, s->pos(), 12, 16)) {
                pro2::Pt pos = mario_.pos();
                pos.y -= 100;
                mario_.set_spawn(pos);
            }
        }
    }
    //mario loses all candy and one live if it falls down
    if (mario_.pos().y > 500) {
        mario_.set_pos(mario_.spawn());
        mario_.take_live();
        window.set_camera_topleft(mario_.spawn());
        mario_.set_hurt(true);
        mario_.set_candy(0);
    }

    if(mario_.lives() <= 0) {
        gameover_ = true;
        gameover_frames_ = 0;
    }
    if(mario_.candy_count() > 5) {
        gameover_ = true;
        gameover_frames_ = 0;
        won_ = true;
    }
}

void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();

    const int left = cam.x - window.width() / 4;
    const int right = cam.x + window.width() / 4;
    const int top = cam.y - window.height() / 4;
    const int bottom = cam.y + window.height() / 4;

    int dx = 0, dy = 0;
    if (pos.x > right) {
        dx = pos.x - right;
    } else if (pos.x < left) {
        dx = pos.x - left;
    }
    if (pos.y < top) {
        dy = pos.y - top;
    } else if (pos.y > bottom) {
        dy = pos.y - bottom;
    }

    window.move_camera({dx, dy});
}

void Game::gameover(pro2::Window& window) {
    if(won_) window.clear(0x00ff00);
    else window.clear(0xff0000);
    
    Pt cam = window.camera_center();
    int win_w = window.width();
    int win_h = window.height();

    Pt pos = {
        cam.x - win_w / 2 + (win_w - 400) / 2,
        cam.y - win_h / 2 + (win_h - 250) / 2
    };
    if(won_) paint_sprite(window, pos, gg_sprite_, false);
    else paint_sprite(window, pos, game_over_sprite_, false);

}

void Game::update(pro2::Window& window) {
    process_keys(window);
    if(not paused_) {
        update_objects(window);
        update_camera(window);            
    }
}

void Game::paint(pro2::Window& window) {
    if(gameover_) {
        gameover(window);
        return;
    }
    window.clear(sky_blue);

    // only paint platforms near mario
    pro2::Rect extra_rect = mario_.get_rect_extra(500);

    auto nearby_platforms = platform_finder_.query(extra_rect);
    for (const Platform* p : nearby_platforms) {
        if (p) p->paint(window); //check for nullpointers in order to avoid segmentation faults, even though it shouldn't be necessary
    }

    mario_.paint(window);
    

    // only paint stoplights near mario
    auto nearby_stoplights = stoplight_finder_.query(extra_rect);
    for (const Stoplight* s : nearby_stoplights) {
        if (s) s->paint(window);
    }

    int mid = bar_.mid();
    if(mid == -1) {
        //only paint bombs near mario
        auto nearby_bombs = bomb_finder_.query(extra_rect);
        for(const Bomb* s : nearby_bombs) {
            if(s) s->paint(window);
        }
    }
    else if(mid == 1) {
        //only paint candy near mario
        auto nearby_candy = candy_finder_.query(extra_rect);
        for(const Candy* s : nearby_candy) {
            if(s) s->paint(window);
        }
    }

    auto nearby_checkpoints = checkpoint_finder_.query(extra_rect);
    for(const Checkpoint* s : nearby_checkpoints) {
        if(s) s->paint(window);
    }

    bar_.paint(window);
}