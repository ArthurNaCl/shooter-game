#include <math.h>
#include <raylib.h>

#include "utils.h"

float distanceBetweenPoints(Vector2 p1, Vector2 p2)
{
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}