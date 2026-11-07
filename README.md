# Airport Traffic Management System

A console-based airport traffic management system developed in C as a university Data Structures project.

The system uses linked lists to organize flights, manage passengers, handle emergency landing priorities, and store information in text files.

## Features

- Add and manage arrival and departure flights.
- Handle emergency flights with landing priority rules.
- Organize flights chronologically using sorted linked lists.
- Land, depart, and cancel flights.
- Maintain an archive of completed and cancelled flights.
- Add, remove, and display passengers for individual flights.
- Search for flights by their IDs.
- Display flight information and current statuses.
- Load and save flight and passenger records using text files.

## Technologies and Concepts

- C Programming Language
- Data Structures
- Singly Linked Lists
- Dynamic Memory Allocation
- Pointers and Structures
- File Handling
- Sorted Insertion

## Project Structure

- `main.c` — Main source code containing the airport management system.
- `flight.txt` — Flight records.
- `passenger.txt` — Passenger records.

## How to Run

1. Install a C compiler such as GCC.
2. Place `main.c`, `flight.txt`, and `passenger.txt` in the same directory.
3. Compile the program:

   `gcc main.c -o airport`

4. Run the compiled executable from the same directory as the text files.
5. Use the console menu to manage flights and passengers.

The program saves flight and passenger data to the text files when exiting through the menu.

## Project Information

Developed as part of a university Data Structures course to practice linked lists, dynamic memory management, and file operations in C.
