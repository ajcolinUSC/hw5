/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <vector>

#include "mothership.h"
#include "seafloor_survey.h"

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey;

  int robotCount;
  std::vector<int> lastSafeSegment;
  std::vector<int> investigatedUntil;
  std::vector<int> active;
  std::vector<char> isActive;
  bool investigating = false;
  SearchResult result{false, Location{}};

  void activate(int robot);
  int position(int robot) const;
  bool runLockstep();
  bool advanceTo(int robot, int target);
  bool isHot(int robot, int depth) const;
  bool investigate(int robot, int depth);
};
