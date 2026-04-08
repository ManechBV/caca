#include "utils.h"

#include <math.h>

double   deg_to_rad(double deg)
{
    return (deg / (180.0f / M_PI));
}

double   rad_to_deg(double rad)
{
    return (rad * (180.0f / M_PI));
}
