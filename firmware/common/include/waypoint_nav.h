#pragma once

#include "waypoint.h"

double waypointDistanceMeters(const Waypoint& wp, double lat, double lon);
double waypointBearingDegrees(const Waypoint& wp, double lat, double lon);
