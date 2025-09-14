#ifndef GEOMETRY_HH
#define GEOMETRY_HH

namespace pro2 {

struct Pt {
    int x = 0, y = 0;
};

/**
 * @brief Compara dos punts del pla
 * 
 * La comparació és necessària per poder fer servir `Pt` com la clau d'un `map`.
 * La comparació utilitza primer la coordenada `x` (com si fos més "important"), 
 * i, quan les `x`s són iguals, la coordenada `y`.
 */
inline bool operator<(const Pt& a, const Pt& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

struct Rect {
    int left, right, top, bottom;
    Rect() : left(0), right(0), top(0), bottom(0) {}
    Rect(int l, int r, int t, int b) : left(l), right(r), top(t), bottom(b) {}
};

template <typename T>
Rect get_rect(const T& obj) {
    return Rect(obj.pos.x, obj.pos.x + obj.width, obj.pos.y, obj.pos.y + obj.height);
}

}

#endif