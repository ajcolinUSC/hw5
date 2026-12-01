/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

namespace
{
  constexpr int LEVEL_STEP = 2000;
  constexpr int LEAD_STEP = 1000;
  constexpr int LEAD_GRACE = 5000;
  // Much denser than the ~0.001 per segment background debris.
  constexpr int SHORT_WINDOW = 1000;
  constexpr int SHORT_THRESHOLD = 7;
  constexpr int LONG_WINDOW = 3000;
  constexpr int LONG_THRESHOLD = 13;
}

Search::Search(Mothership &mothership)
    : mothership(mothership),
      seafloorSurvey(mothership.getRobotCount()),
      robotCount(mothership.getRobotCount()),
      lastSafeSegment(robotCount, 0),
      investigatedUntil(robotCount, 0),
      isActive(robotCount, 0)
{
  for (const Location &abyss : mothership.getAbysses())
  {
    lastSafeSegment[abyss.robot] = std::max(0, std::min(TETHER_LENGTH, abyss.segment - 1));
  }
}

int Search::position(int robot) const
{
  return mothership.getRobotPosition(robot);
}

void Search::activate(int robot)
{
  if (!isActive[robot])
  {
    isActive[robot] = 1;
    active.push_back(robot);
  }
}

bool Search::isHot(int robot, int depth) const
{
  return seafloorSurvey.countDebris(robot, depth - SHORT_WINDOW, depth) >= SHORT_THRESHOLD ||
         seafloorSurvey.countDebris(robot, depth - LONG_WINDOW, depth) >= LONG_THRESHOLD;
}

bool Search::advanceTo(int robot, int target)
{
  target = std::min(target, lastSafeSegment[robot]);
  while (position(robot) < target)
  {
    mothership.switchToRobot(robot);
    const DriveResult drive = mothership.driveActiveRobot(
        std::min(MAX_SEGMENTS_PER_DRIVE, target - position(robot)));

    if (drive.reason == DriveStopReason::ShipwreckFound)
    {
      result = SearchResult{true, Location{robot, position(robot)}};
      return true;
    }
    if (drive.reason == DriveStopReason::DebrisFound)
    {
      const int depth = position(robot);
      seafloorSurvey.recordDebris({robot, depth});
      if (!investigating && depth > investigatedUntil[robot] && isHot(robot, depth))
      {
        if (investigate(robot, depth))
        {
          return true;
        }
      }
    }
  }
  return false;
}

// A debris cluster spans the wreck's robot and both neighbors, so bring all
// three to this depth and sweep them through the cluster together.
bool Search::investigate(int robot, int depth)
{
  investigating = true;

  std::vector<int> trio;
  for (int offset : {-1, 0, 1})
  {
    const int other = (robot + robotCount + offset) % robotCount;
    if (std::find(trio.begin(), trio.end(), other) == trio.end())
    {
      trio.push_back(other);
    }
  }

  for (int other : trio)
  {
    activate(other);
    if (advanceTo(other, depth))
    {
      investigating = false;
      return true;
    }
  }

  int frontier = depth;
  int lastHot = depth;
  while (frontier - lastHot < LEAD_GRACE)
  {
    frontier += LEAD_STEP;
    bool remaining = false;
    for (int other : trio)
    {
      if (position(other) >= lastSafeSegment[other])
      {
        continue;
      }
      remaining = true;
      if (advanceTo(other, frontier))
      {
        investigating = false;
        return true;
      }
    }
    if (!remaining)
    {
      break;
    }
    for (int other : trio)
    {
      if (isHot(other, std::min(frontier, lastSafeSegment[other])))
      {
        lastHot = frontier;
      }
    }
  }

  for (int other : trio)
  {
    investigatedUntil[other] = std::max(investigatedUntil[other], position(other));
  }
  investigating = false;
  return false;
}

bool Search::runLockstep()
{
  int level = 0;
  while (true)
  {
    level += LEVEL_STEP;
    bool remaining = false;
    for (std::size_t i = 0; i < active.size(); ++i)
    {
      const int robot = active[i];
      if (position(robot) >= lastSafeSegment[robot])
      {
        continue;
      }
      remaining = true;
      if (position(robot) < level && advanceTo(robot, level))
      {
        return true;
      }
    }
    if (!remaining)
    {
      return false;
    }
  }
}

SearchResult Search::findShipwreck()
{
  // Clusters span three adjacent robots, so every third robot sees any cluster.
  for (int robot = 1; robot < robotCount; robot += 3)
  {
    activate(robot);
  }
  if (active.empty())
  {
    activate(0);
  }
  if (active.back() + 1 < robotCount - 1)
  {
    activate(robotCount - 1);
  }
  if (runLockstep())
  {
    return result;
  }

  for (int robot = 0; robot < robotCount; ++robot)
  {
    activate(robot);
  }
  if (runLockstep())
  {
    return result;
  }
  return SearchResult{false, Location{}};
}
