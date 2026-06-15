#include "waypoint.h"

#include <ArduinoJson.h>
#include <FS.h>
#include <LittleFS.h>
#include <cmath>

namespace {

double deg2rad(double d) { return d * M_PI / 180.0; }

double haversineMeters(double lat1, double lon1, double lat2, double lon2) {
  constexpr double R = 6371000.0;
  const double dLat = deg2rad(lat2 - lat1);
  const double dLon = deg2rad(lon2 - lon1);
  const double a = sin(dLat / 2) * sin(dLat / 2) +
                   cos(deg2rad(lat1)) * cos(deg2rad(lat2)) * sin(dLon / 2) *
                       sin(dLon / 2);
  return 2 * R * asin(sqrt(a));
}

}  // namespace

bool WaypointStore::loadFromJson(const String& json) {
  JsonDocument doc;
  if (deserializeJson(doc, json)) return false;

  job_id_ = doc["job_id"] | "default";
  points_.clear();

  JsonArray arr = doc["points"].as<JsonArray>();
  if (arr.isNull()) return false;

  for (JsonObject o : arr) {
    Waypoint wp;
    wp.id = o["id"] | 0;
    wp.name = String(o["name"] | "WP");
    wp.lat = o["lat"] | 0.0;
    wp.lon = o["lon"] | 0.0;
    wp.alt = o["alt"] | 0.0;
    wp.completed = false;
    points_.push_back(wp);
  }

  active_index_ = 0;
  advanceToNextIncomplete();
  return !points_.empty();
}

bool WaypointStore::loadFromFile(const char* path) {
  if (!LittleFS.begin(true)) return false;
  if (!LittleFS.exists(path)) return false;
  File f = LittleFS.open(path, "r");
  if (!f) return false;
  const String json = f.readString();
  f.close();
  return loadFromJson(json);
}

bool WaypointStore::saveToFile(const char* path) const {
  if (!LittleFS.begin(true)) return false;
  JsonDocument doc;
  doc["job_id"] = job_id_;
  JsonArray arr = doc["points"].to<JsonArray>();
  for (const auto& wp : points_) {
    JsonObject o = arr.add<JsonObject>();
    o["id"] = wp.id;
    o["name"] = wp.name;
    o["lat"] = wp.lat;
    o["lon"] = wp.lon;
    o["alt"] = wp.alt;
    o["completed"] = wp.completed;
  }
  File f = LittleFS.open(path, "w");
  if (!f) return false;
  if (serializeJson(doc, f) == 0) {
    f.close();
    return false;
  }
  f.close();
  return true;
}

void WaypointStore::setActiveIndex(int idx) {
  if (idx >= 0 && idx < static_cast<int>(points_.size())) {
    active_index_ = idx;
  }
}

Waypoint* WaypointStore::activePoint() {
  if (active_index_ < 0 ||
      active_index_ >= static_cast<int>(points_.size())) {
    return nullptr;
  }
  return &points_[active_index_];
}

const Waypoint* WaypointStore::activePoint() const {
  if (active_index_ < 0 ||
      active_index_ >= static_cast<int>(points_.size())) {
    return nullptr;
  }
  return &points_[active_index_];
}

bool WaypointStore::markActiveComplete(double lat, double lon, double alt,
                                       float hAccMm, uint8_t fixQuality) {
  Waypoint* wp = activePoint();
  if (!wp || wp->completed) return false;

  wp->completed = true;
  appendFieldLog("/field_log.csv", wp->id, wp->name.c_str(), lat, lon, alt,
                 hAccMm, fixQuality);
  advanceToNextIncomplete();
  saveToFile();
  return true;
}

bool WaypointStore::appendFieldLog(const char* path, int pointId,
                                   const char* name, double lat, double lon,
                                   double alt, float hAccMm,
                                   uint8_t fixQuality) const {
  if (!LittleFS.begin(true)) return false;
  const bool exists = LittleFS.exists(path);
  File f = LittleFS.open(path, exists ? "a" : "w");
  if (!f) return false;
  if (!exists) {
    f.println("timestamp,point_id,name,lat,lon,alt,h_acc_mm,fix_type");
  }
  f.printf("%lu,%d,%s,%.8f,%.8f,%.2f,%.1f,%u\n", millis(), pointId, name, lat,
           lon, alt, hAccMm, fixQuality);
  f.close();
  return true;
}

void WaypointStore::advanceToNextIncomplete() {
  for (size_t i = 0; i < points_.size(); ++i) {
    if (!points_[i].completed) {
      active_index_ = static_cast<int>(i);
      return;
    }
  }
  active_index_ = -1;
}

// Exported helpers for rover UI
double waypointDistanceMeters(const Waypoint& wp, double lat, double lon) {
  return haversineMeters(lat, lon, wp.lat, wp.lon);
}

double waypointBearingDegrees(const Waypoint& wp, double lat, double lon) {
  const double y =
      sin(deg2rad(wp.lon - lon)) * cos(deg2rad(wp.lat));
  const double x = cos(deg2rad(lat)) * sin(deg2rad(wp.lat)) -
                   sin(deg2rad(lat)) * cos(deg2rad(wp.lat)) *
                       cos(deg2rad(wp.lon - lon));
  const double brng = atan2(y, x) * 180.0 / M_PI;
  return fmod(brng + 360.0, 360.0);
}
