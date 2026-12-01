/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

#include <algorithm>

SeafloorSurvey::SeafloorSurvey(int robotCount)
    : debris(robotCount)
{
}

void SeafloorSurvey::recordDebris(Location location)
{
  debris[location.robot].push_back(location.segment);
}

int SeafloorSurvey::countDebris(int robot, int from, int to) const
{
  const std::vector<int> &found = debris[robot];
  auto low = std::upper_bound(found.begin(), found.end(), from);
  auto high = std::upper_bound(found.begin(), found.end(), to);
  return static_cast<int>(high - low);
}
