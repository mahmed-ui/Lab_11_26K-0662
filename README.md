# Programming Lab 11: Structures and Dynamic Memory Allocation

**Course:** Programming Fundamentals, BSCS, FAST-NUCES Karachi
**Lab:** 11
**Language:** C

This repository contains my solutions to Lab 11. The lab covers structures in C, from basic structures to nested structures, arrays of structures, structure pointers, and dynamic memory allocation (`malloc`, `realloc`, `free`) with structures.

---

## Topics Covered

- Defining and using structures (`struct`, `typedef`)
- Nested structures (a structure inside another structure)
- Arrays of structures
- Pointers to structures (the `->` operator) and passing structures to functions by value and by pointer
- Dynamic memory allocation for arrays of structures using `malloc()`, `realloc()` and `free()`
- A pointer member inside a structure (a dynamically allocated string)
- String handling (`strcpy`, `strcmp`, `strlen`, `tolower`, `isalnum`, `isdigit`)
- Menu-driven programs using `do-while` loops

---

## Tasks

| # | File | Title | Concept |
|---|------|-------|---------|
| 1 | `Task #1.c` | Coffee Shop Loyalty Card | Structure |
| 2 | `Task #2.c` | Pizza Delivery Order with Address and Timestamp | Nested structure |
| 3 | `Task #3.c` | Video Game Character Roster | Array of structures |
| 4 | `Task #4.c` | Smart Home Device Controller | Structure pointer |
| 5 | `Task #5.c` | Student Exam Seating System | Structures with DMA |
| 6 | `Task #6.c` | Temperature Monitoring and Alert System | Structures with DMA |
| 7 | `Task #7.c` | Digital Library Checkout Logger | Nested structure with DMA |
| 8 | `Task #8.c` | Car Rental Duration and Cost Calculator | Structures with DMA |
| 9 | `Task #9.c` | Real-Time Event Attendance Counter | Structures with DMA |
| 10 | `Task #10.c` | Medication Inventory Manager | Nested structure with DMA |

---

## Task Details

### Task 1: Coffee Shop Loyalty Card
A coffee shop stores each customer's name, card number, cups bought and total amount spent in a `LoyaltyCard` structure.

- Reads two cards directly in `main()` and compares which customer bought more cups
- `printCard()` takes the structure **by value** and prints a formatted card
- Calculates the average spent per cup
- Assigns a tier with a `switch` statement: Bronze (under 10), Silver (10 to 24), Gold (25 to 49), Platinum (50 and above)
- `addCups()` takes a **pointer** to update cups and amount spent
- A `while` loop adds bonus cups (1 free cup for every 10 cups) until no more bonus can be earned

### Task 2: Pizza Delivery Order
A `PizzaOrder` structure contains two nested structures: `Address` (street, city, postal code) and `TimeStamp` (hour, minute, second).

- Compares two city names letter by letter with a `for` loop
- Checks each postal code character with a `while` loop and prints "Invalid" for non-digits
- Finds which order was placed earlier by converting time to seconds from midnight
- `swapOrders()` swaps two whole orders using a temporary variable
- A `do-while` loop validates the minutes to add (1 to 120), then calculates the delivery time and prints "Next day delivery" if it passes midnight
- `printComparison()` prints a side-by-side table using nested dot access

### Task 3: Video Game Character Roster
An array of `Character` structures (name, class, health, attack, defense, speed, power score).

- Rejects duplicate names, comparing case-insensitively with `tolower()`
- Validates each stat range with `while` loops
- Calculates `powerScore = (health x 0.3) + (attack x 0.3) + (defense x 0.2) + (speed x 0.2)`
- Finds the character with the highest power score, counts Warriors, Mages and Archers, and warns about overpowered characters
- `printRoster()` and `printCharacterCard()` display the results

### Task 4: Smart Home Device Controller
A `Device` structure (name, type, power rating, ON/OFF state, level, hours used). The tasks work through **pointers to structures**.

- `toggleDevice()`, `setLevel()`, `calculatePowerUsage()`, `updateHours()`, `printDeviceStatus()`
- `masterOff()` turns off every device using **pointer arithmetic**
- Counts devices that are ON, finds the device using the most power and the total consumption
- Warns if the most-used device exceeds 8 hours
- Calculates the daily energy cost at Rs. 15 per kWh

### Task 5: Student Exam Seating System
A `Seat` structure with a dynamically allocated `studentName` (`char *`).

- `malloc()` for the array, and `malloc(strlen(name) + 1)` for each name
- `isValidRoll()` checks the length (6 to 12) and that every character is alphanumeric
- Rejects duplicate roll numbers (case-insensitive)
- Sorts by roll number, then generates seat codes in the format `H<hall>-S<seat>` based on the hall capacity
- Adds students with `realloc()`, and removes students by freeing the name, shifting records and shrinking the array
- Searches by roll number, displays the plan grouped by hall, and frees all memory before exit

### Task 6: Temperature Monitoring and Alert System
A dynamic array of `Reading` structures (hour, minute, temperature).

- Appends readings with `realloc()` and deletes readings by shifting and shrinking
- Validates time values and rejects a reading earlier than the previous one
- Reports the highest and lowest temperature with their times
- Counts readings above the high threshold and below the low threshold
- Calculates average and range, detects sudden changes of more than 5 degrees C, and finds the longest continuous alert period

### Task 7: Digital Library Checkout Logger
A `Checkout` structure with nested `Date` structures for the checkout date and the due date.

- Dynamic array that grows with `realloc()` on checkout and shrinks when a book is returned
- `calculateDueDate()` moves forward one day at a time, handling different month lengths and leap years
- Limits each member to three books
- Lists overdue books for a given date and calculates a fine of Rs. 20 per late day
- Shows the number of books per member and a table of all records

### Task 8: Car Rental Duration and Cost Calculator
A `Rental` structure stored in a dynamic array that grows with every new rental.

- Converts every duration to hours (1 day = 24 hours)
- Different hourly and daily rates for Economy, Sedan and Luxury cars
- 10% discount for rentals over 7 days, 5% discount over 3 days, then 16% sales tax
- Fixed fleet size per car type; rejects a rental when no car is available
- Uses pointers to calculate total rental time, the longest rental and revenue per car type
- Prints an invoice for each customer and a summary of the day

### Task 9: Real-Time Event Attendance Counter
A `Gate` structure (ID, entries, exits, open/closed) in a dynamic array.

- Adds gates with `realloc()` and records entries and exits through a menu
- Calculates total attendance and the number of people currently inside
- Rejects entries that exceed the maximum capacity and exits larger than the number inside
- Warns when the venue reaches 90% of capacity
- Closed gates refuse entries but still appear in reports
- Shows each gate's share of attendance and sorts gates from highest to lowest attendance

### Task 10: Medication Inventory Manager
A `Medicine` structure with a nested `Date` for the expiry month and year, stored in a dynamic array.

- Adds medicines (growing with `realloc()`) and removes them (shifting and shrinking)
- Prevents duplicate names (case-insensitive)
- Sell option (rejects sales larger than the stock and shows the bill) and Restock option
- Calculates the total inventory value and finds the medicine with the highest stock value
- Low-stock alerts, and a list of expired medicines and those expiring within 3 months
- Searches by name and displays the complete inventory before exiting

---


## Notes

- Task 3: with the formula given in the lab, the maximum possible power score is 370, so the overpowered warning (`powerScore > 700`) can never trigger.
- The lab PDF has a few typos (for example, the `TimeStamp` table lists address members). I used `hour`, `minute` and `second` for `TimeStamp`.

---

## Author
Mohammad Ahmed
BSCS student, FAST-NUCES Karachi
