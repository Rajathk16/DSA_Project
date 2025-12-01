# Train Route Demo

This small C++ demo implements a doubly-linked list of stations and prints step-by-step output that is suitable for taking a clean screenshot.

## Files

- `train_route.cpp` — Demo program that shows adding, inserting, removing stations and prints a boxed final route.

## Build (Windows PowerShell)

If you have `g++` installed (MinGW, MSYS2, or similar), run:

```powershell
g++ train_route.cpp -o train_route.exe
.\train_route.exe
```

Or compile and run in two commands:

```powershell
g++ train_route.cpp -o train_route.exe; .\train_route.exe
```

## Expected Output

When you run the program you will first be required to create a single initial station. The interactive menu is shown only after the first station exists.

Example interactive session (user input shown after prompts):

========================================
Train Route Interactive Demo
========================================
No stations exist. Please create the first station (required) or type 'exit' to quit: Airport
Created station 'Airport' as the first station.
Forward: Airport

Choose an action:
 1) Add station at end
 2) Add station at beginning
 3) Insert after station
 4) Remove station by name
 5) Remove at beginning
 6) Remove at end
 7) Remove at position (1-based)
 8) Display route (forward/backward)
 9) Show station count
 0) Exit
Choice: 1
Enter station name to add at end: Central
Forward: Airport -> Central
Choice: 1
Enter station name to add at end: Parkside
Forward: Airport -> Central -> Parkside
Choice: 8
Forward: Airport -> Central -> Parkside
Backward: Parkside -> Central -> Airport
Choice: 0
Exiting. Goodbye!


## Notes

- The program frees allocated memory before exiting.
- Modify `main()` to change demo steps or station names.

Enjoy your screenshot! If you want the program to pause between steps for interactive screenshots, I can add short prompts or sleeps — tell me which you'd prefer.
