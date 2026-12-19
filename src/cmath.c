#include <stdbool.h>

#include "cmath.h"

bool point_in_rect(Vector2 point, Rectangle rect) {
    return rect.x <= point.x && rect.y <= point.y && point.x <= (rect.x + rect.width) &&
           point.y <= (rect.y + rect.height);
}
