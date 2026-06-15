#pragma once

#include <Arduino.h>
#include <vector>

struct Waypoint {
  int id = 0;
  String name;
  double lat = 0;
  double lon = 0;
  double alt = 0;
  bool completed = false;
};

class WaypointStore {
 public:
  bool loadFromJson(const String& json);
  bool loadFromFile(const char* path = "/waypoints.json");
  bool saveToFile(const char* path = "/waypoints.json") const;

  const std::vector<Waypoint>& points() const { return points_; }
  std::vector<Waypoint>& points() { return points_; }

  int activeIndex() const { return active_index_; }
  void setActiveIndex(int idx);

  Waypoint* activePoint();
  const Waypoint* activePoint() const;

  bool markActiveComplete(double lat, double lon, double alt, float hAccMm,
                          uint8_t fixQuality);
  bool appendFieldLog(const char* path, int pointId, const char* name,
                      double lat, double lon, double alt, float hAccMm,
                      uint8_t fixQuality) const;

  String jobId() const { return job_id_; }

 private:
  String job_id_;
  std::vector<Waypoint> points_;
  int active_index_ = 0;

  void advanceToNextIncomplete();
};
