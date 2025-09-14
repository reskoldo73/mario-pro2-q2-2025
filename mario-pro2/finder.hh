#ifndef FINDER_HH
#define FINDER_HH

#include "geometry.hh"
#include <set>
#include <vector>
#include <map>

inline bool intersects(const pro2::Rect& a, const pro2::Rect& b) {
    return not (a.right < b.left or b.right < a.left or
                a.bottom < b.top or b.bottom < a.top);
}

const int cellsize = 2000;
const int dimensions = 20001;
const int gridsize = dimensions / cellsize;

template <class T>
class Finder {
    std::set<const T*> objects; //all objects currently stored
    std::vector<std::vector<std::set<const T*>>> grid; //2D matrix/grid with a set of pointers to objects overlapping each cell
    std::map<const T*, pro2::Rect> rects; //stores the last rectangle for each object, otherwise, the update method wouldn't work

    /**
     * @pre r is a valid Rect
     * @post returns all the grid cells that r intersects
     */
    static std::vector<std::pair<int, int>> getcells(const pro2::Rect& r) {
        //clamps the solution to avoid out of bounds indexes
        int left = std::max(0, r.left / cellsize);
        int top = std::max(0, r.top / cellsize);
        int right = std::min(gridsize - 1, (r.right - 1) / cellsize);
        int bot = std::min(gridsize - 1, (r.bottom - 1) / cellsize);
        std::vector<std::pair<int, int>> cells;
        for (int x = left; x <= right; ++x) {
            for (int y = top; y <= bot; ++y) {
                cells.push_back({x, y});
            }
        }
        return cells;
    }
public:
    Finder() : grid(gridsize, std::vector<std::set<const T*>>(gridsize)) {}

    void add(const T *t) {
        if (objects.count(t)) return; //doesn't add if it's already there
        objects.insert(t);
        rects[t] = t->get_rect();
        for (auto cell : getcells(rects[t]))
            grid[cell.first][cell.second].insert(t);
    }

    void remove(const T *t) {
        if (!objects.count(t)) return; //doesn't remove if it's not there
        for (auto cell : getcells(rects[t]))
            grid[cell.first][cell.second].erase(t);
        objects.erase(t);
        rects.erase(t);
    }

    void update(const T *t) {
        if (!objects.count(t)) return;
        pro2::Rect old_rect = rects[t];
        pro2::Rect new_rect = t->get_rect();
        if (old_rect.left == new_rect.left and old_rect.right == new_rect.right and
            old_rect.top == new_rect.top and old_rect.bottom == new_rect.bottom) {
            return; //it doesn't update if the rectangle hasn't changed
        }
        for (auto cell : getcells(old_rect))
            grid[cell.first][cell.second].erase(t);
        rects[t] = new_rect;
        for (auto cell : getcells(new_rect))
            grid[cell.first][cell.second].insert(t);
    }


    /**
     * @brief returns the set of objects totally or partially inside 'rect'
     * the cost should be O(log n)
     * @param rect the rectangle where the search will take place
     * 
     * @returns a set of pointers to the objects having a
     *          rectangle partially or totally inside of 'rect'
     * 
     */
    std::set<const T *> query(pro2::Rect qrect) const {
        std::set<const T*> result, seen;
        for (auto cell : getcells(qrect)) {
            for (const T* t : grid[cell.first][cell.second]) {
                //avoids duplicates and checks intersection
                if (!seen.count(t) and intersects(t->get_rect(), qrect)) {
                    result.insert(t);
                    seen.insert(t);
                }
            }
        }
        return result;
    }


};

#endif