#ifndef GAME_HH
#define GAME_HH

#include <vector>
#include <list>
#include "mario.hh"
#include "platform.hh"
#include "window.hh"
#include "stoplight.hh"
#include "utils.hh"
#include "finder.hh"
#include "statbar.hh"
#include "bomb.hh"
#include "candy.hh"
#include "checkpoint.hh"

class Game {
    Mario                 mario_;
    Finder<Platform> platform_finder_;
    Finder<Stoplight> stoplight_finder_;
    std::list<Platform> platforms_;
    std::list<Stoplight> stoplights_;
    Bar                 bar_;

    Finder<Bomb> bomb_finder_;
    std::list<Bomb> bombs_;
    Finder<Candy> candy_finder_;
    std::list<Candy> candies_;
    Finder<Checkpoint> checkpoint_finder_;
    std::list<Checkpoint> checkpoints_;

    bool finished_;
    bool paused_;
    
    bool gameover_;
    int gameover_frames_;
    bool won_ = false;

    void process_keys(pro2::Window& window);
    void update_objects(pro2::Window& window);
    void update_camera(pro2::Window& window);
    void gameover(pro2::Window& window);

 public:
    Game(int width, int height);

    void update(pro2::Window& window);
    void paint(pro2::Window& window);

    bool is_finished() const {
        return finished_;
    }

 private:
    static constexpr int sky_blue = 0x5c94fc;
    static const std::vector<std::vector<int>> game_over_sprite_;
    static const std::vector<std::vector<int>> gg_sprite_;
};

#endif