# Task 3: Valve Timing Planner for a Sorter

## Project Description
This C++ program calculates puff timing for bad grains using camera detection time and valve flight time.

## How It Works
1. Reads flight times for 64 valves.
2. Reads 12 bad grain records from bad_grains.csv.
3. Calculates the centre time by adding camera time and flight time.
4. Sets the puff window 1000 microseconds before and after the centre.
5. Merges overlapping puff windows for the same valve.
6. Sorts the final puffs by start time.
7. Saves the result in puffs.csv.

## Manual Testing

For Grain 1:
- Camera time = 100000 us
- Valve = 0
- Flight time = 18747 us
- Centre time = 118747 us
- Puff window = 117747 to 119747 us

For Grain 2:
- Camera time = 101000 us
- Valve = 0
- Flight time = 18747 us
- Centre time = 119747 us
- Puff window = 118747 to 120747 us

Both puff windows overlap, so they are merged into one puff:

Valve 0: 117747 to 120747 us.

This matches the program output.

## Why Late Puff Is Bad
A late puff may fail to remove the intended bad grain because the grain may already have passed the sorting point. Accurate timing is important for correct sorting.

## Output
The program generated 11 final puff records from 12 bad grain records.

This project is an offline timing simulation and does not control physical sorting equipment.
