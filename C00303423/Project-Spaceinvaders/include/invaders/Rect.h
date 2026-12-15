#pragma once

namespace si {

struct Rect {
    float x = 0.f;
    float y = 0.f;
    float w = 0.f;
    float h = 0.f;

    // Axis-aligned overlap. Rectangles that merely TOUCH on an edge do not collide.
    bool intersects(const Rect& other) const;
};

}
