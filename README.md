# Train Route Management System

A simple C++ program that demonstrates linked list operations for managing a train route with stations. This program allows users to insert, delete, display, and count stations in a train route through an interactive menu.

## Features

- **Insert Operations**:
  - Insert station at the beginning
  - Insert station at the end
  - Insert station at a specific position

- **Delete Operations**:
  - Delete the first station
  - Delete the last station
  - Delete a station by name

- **Display and Count**:
  - Display the entire train route
  - Count the total number of stations

- **Memory Management**: Automatic memory cleanup with destructor to prevent memory leaks.

## Prerequisites

- C++ compiler (e.g., g++, clang++)
- Standard C++ libraries (iostream, string)

## Compilation

Compile the program using a C++ compiler:

```bash
g++ train_route.cpp -o train_route
```

## Running the Program

Execute the compiled program:

```bash
./train_route
```

## Usage

The program presents an interactive menu with the following options:

1. **Insert at beginning**: Add a new station at the start of the route.
2. **Insert at end**: Add a new station at the end of the route.
3. **Insert at position**: Add a new station at a specific position (1-based index).
4. **Delete beginning**: Remove the first station from the route.
5. **Delete end**: Remove the last station from the route.
6. **Delete by station name**: Remove a station by its name.
7. **Display route**: Show the current train route.
8. **Count stations**: Display the total number of stations.
9. **Exit**: Quit the program.

### Input Notes

- Station names can include spaces (e.g., "New York Central").
- Positions are 1-based (1 for the first station, 2 for the second, etc.).
- Invalid positions or non-existent station names will display error messages.

## Example Usage

```
--- Train Route System ---
1. Insert at beginning
2. Insert at end
3. Insert at position
4. Delete beginning
5. Delete end
6. Delete by station name
7. Display route
8. Count stations
9. Exit

Enter choice: 2
Enter station name: Central Station
Choice: 2
Enter station name: Airport Terminal
Choice: 7

Train Route: Central Station -> Airport Terminal

Choice: 8

Total Stations: 2

Choice: 9
```

## Code Structure

- **Node**: Struct representing a station with name and next pointer.
- **TrainRoute**: Class managing the linked list with all operations.
- **main()**: Interactive menu loop for user input.

## Issues Fixed

- Added `#include <string>` for proper string handling.
- Implemented destructor to free allocated memory.
- Changed input handling to use `getline()` for station names with spaces.
- Added `cin.ignore()` to handle newline characters after integer input.

## License

This project is for educational purposes. Feel free to modify and distribute.
