// bridges.cpp
// Charles Emerson
// Created: 23 September 2019
// Updated: 05 November 2025
//
// For CS 411 Fall 2025
// Source for function build
// Solution to Assignment 5, Exercise A
//
// This is a fork from my solution for Assignment 2, Exercise A
// https://github.com/cjemerson/cs411_hw5/

#include "bridges.hpp"


/***** FUNCTION DECLARATIONS *****/

// (RECURSIVE) Helper function
// (definition and documentation below)
int bridges_recurse(const std::vector<Bridge>::const_iterator & start, const std::vector<Bridge>::const_iterator & end, std::vector<int> & memoizedResults, int i = 0, int nextWestCity = -1, int nextEastCity = -1);

// Helper function
// (definition and documentation below)
void sortAndCull(std::vector<std::vector<int>> & bridges);

/***** PUBLIC INTERFACE FUNCTION DEFINITION *****/

// bridges - Wrapper function (RECURSIVE)
// Finds the maximum cumulative toll possible for a given a set of
// bridges. Bridges can be combined if they do not start from the
// same West city, end at the same East city or cross another.
//
// The following defines crossing bridges:
//   Two bridges {w1, e1, t1} and {w2, e2, t2} cross,
//     if (w1 < w2 and e1 > e2) or (w1 > w2 and e1 < e2)
//
// The bridge format is {West city number, East city number, toll}
//
// Preconditions:
//   * w must be greater than the maximum West City
//   * e must be greater than the maximum East City
//   * bridges is a vector of size-3 vectors
int bridges(int w, int e, const std::vector<Bridge> & bridges)
{
    (void) w, (void) e; // To suppress -Wunused-parameter

    // Create a vector at least the same size as the sorted-and-culled copy
    std::vector<int> memoizedResults(bridges.size(), 0);

    // Create a copy of bridges, sort the copy, and cull duplicates
    std::vector<Bridge> bridges_copy{bridges};
    sortAndCull(bridges_copy);

    return bridges_recurse(bridges_copy.cbegin(), bridges_copy.cend(), memoizedResults);
}


/***** RECURSIVE WORKHORSE FUNCTION DEFINITION *****/

// bridges_recurse - Workhorse function (RECURSIVE)
// Finds the maximum toll by recursively combining of bridges that do
// not cross. The variable i is the index of the bridge currently
// considered. The variables nextWestCity and nextEastCity represent
// the lowest bridge connections under consideration.
//
// Default args (See declaration):
//   * i = 0
//   * nextWestCity = -1
//   * nextEastCity = -1
// Preconditions:
//   * i is zero, nextWestCity and nextEastCity are initially negative
//      (in the first recursive call).
//   * start and end point to a vector of bridges sorted according to sortAndCull()
//   * memoizedResults is filled with zeroes
// Invariants:
//   * [nextWestCity, max West City] is available for a bridge or
//      nextWestCity > max West city.
//   * [nextEastCity, max East City] is available for a bridge or
//      nextEastCity > max East city.
int bridges_recurse(const std::vector<Bridge>::const_iterator & start, const std::vector<Bridge>::const_iterator & end, std::vector<int> & memoizedResults, int i, int nextWestCity, int nextEastCity)
{
    // If we are at the end of the bridges
    if (start == end)
    {
        return 0;
    }

    auto with_bridge_toll = 0;

    // If we can place a bridge
    if (nextWestCity < (*start)[0] && nextEastCity < (*start)[1])
    {
        // Use the memoized result if we have it
        if ( !(with_bridge_toll = memoizedResults[i]) )
        {
            // Try with the bridge
            with_bridge_toll = (*start)[2] + bridges_recurse(start+1, end, memoizedResults, i + 1, (*start)[0], (*start)[1]);

            // Save the result (using this bridge)
            memoizedResults[i] = with_bridge_toll;
        }
    }

    // Try without the bridge
    auto without_bridge_toll = bridges_recurse(start+1, end, memoizedResults, i + 1, nextWestCity, nextEastCity);

    // Return the max
    return std::max(with_bridge_toll, without_bridge_toll);;
}


/***** HELPER FUNCTION DEFINITIONS *****/

// sortAndCull - Helper function (Modifies the set of bridges)
// Sorts the set of bridges in ascending order of West to East cities,
// then in descending order of toll. Duplicate bridges with less than
// or equal toll are removed from the set of bridges.
void sortAndCull(std::vector<std::vector<int>> & bridges)
{
    // Sort bridges in the following order:
    //   1) Ascending order of West city numbers (Lowest to Highest)
    //   2) Ascending order of East city numbers (Lowest to Highest)
    //   3) Descending order of bridge tolls (Highest to Lowest)
    std::sort(bridges.begin(), bridges.end(),
        [](const auto & a, const auto & b)
        {
            return std::forward_as_tuple(a[0], a[1], -a[2]) < std::forward_as_tuple(b[0], b[1], -b[2]);
        });

    // Cull every subsequent duplicate bridge after the first.
    // (Duplicate bridges, which have the same West and East cities,
    // are consecutive in order of highest toll to lowest toll.)
    int last_w = -1, last_e = -1;

    auto it = std::remove_if(bridges.begin(), bridges.end(),
        [&](const auto & bridge)
        {
            auto value = bridge[0] == last_w && bridge[1] == last_e;
            last_w = bridge[0], last_e = bridge[1];
            return value;
        });

    bridges.erase(it, bridges.end());
}
