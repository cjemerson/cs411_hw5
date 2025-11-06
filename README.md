# cs411_hw5
CS411 Homework 5 - Maximum Toll Bridges Problem [Dynamic Programming]

Charles Emerson

Largely based on: [Maximum Toll Bridges Problem [Exhaustive Search]](https://github.com/cjemerson/cs411_hw2/)


# Requires
[doctest.h](https://github.com/doctest/doctest)

# The Algorithm
My algorithm for solving the maximum toll bridges problem is as follows:

Sort bridges in the following order:
  1. Ascending order of West Cities (Lowest to Highest), then
  2. Ascending order of East Cities (Lowest to Highest), then
  3. Descending order of toll

Remove each bridge that has the same West and East city of the previous bridge

Recurse on the set of bridges, using the stack to hold the index of the current bridge under consideration, and the next highest West and East cities available to build a bridge from 
  1. If we are at the end of the set of bridges, then return 0
  2. If we can build the current bridge
     1. If we have memoized the result, then use the saved maximum toll of using the bridge
     2. Otherwise, try with the bridge and save the result
  3. Try without the bridge
  4. Return the maximum cumulative toll found


# Python Psuedo-Code

``` python
def bridges(_, _, bridges):
    memoizedResult = [0] * len(bridges)
    sortAndCull(bridges)
    return build_recurse(bridges.begin(), bridges.end(), memoizedResult)

def bridges_recurse(start, end, memoizedResult, index = 0, nextWestCity = -1, nextEastCity = -1):

    # If we are at the end of the list of bridges
    if (start == end):
        return 0

    currentBridge = *start
    with_bridge_toll = 0

    # If we can, try placing the currentBridge
    if (nextWestCity < currentBridge.westCity and nextEastCity < currentBridge.eastCity):

      # Use the memoized result, if we have it
      if (memoizedResult[i]):
        with_bridge_toll = memoizedResult[i]

      # Otherwise calculate and save the result
      else:
          with_bridge_toll = currentBridge.toll + build_recurse(start + 1, end, memoizedResult, index + 1, currentBridge.westCity + 1, currentBridge.eastCity + 1)
          memoizedResult[i] = with_bridge_toll

    # Try without placing the currentBridge
    without_bridge_toll = build_recurse(start + 1, end, memoizedResult, index + 1, nextWestCity, nextEastCity)

    # Return the cumulative maximum toll
    max_toll = max(with_bridge_toll, without_bridge_toll)
    return max_toll

def sortAndCull(bridges):
    # Sort West/A then East/A then Toll/D
    # (Left -> Right, where A = Ascending order and D = Descending order)
    sort(bridges)

    # A bridge is duplicate (with a less than or equal toll) if it has the same West and East cities as the previous bridge
    remove_subsequent_duplicates(bridges)
```
