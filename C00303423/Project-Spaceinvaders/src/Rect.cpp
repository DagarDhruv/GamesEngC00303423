#include "invaders/Rect.h"

namespace si {

bool Rect::intersects(const Rect& o) const {
    return x < o.x + o.w && x + w > o.x &&
           y < o.y + o.h && y + h > o.y;
}

}
