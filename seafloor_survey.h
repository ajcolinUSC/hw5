/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  explicit SeafloorSurvey(int robotCount);

  void recordDebris(Location location);

  int countDebris(int robot, int from, int to) const;

private:
  std::vector<std::vector<int>> debris;
};
