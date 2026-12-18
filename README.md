# CS 300 – Data Structures and Algorithms

## Project Reflection

### What was the problem you were solving in the projects for this course?

In these projects, I worked on developing a course advising program for ABCU. The goal was to create a program that would allow academic advisors to view a list of courses in alphanumeric order and search for individual courses to see their titles and prerequisites. Project One focused on planning the program and comparing different data structures, while Project Two involved turning that planning into a working C++ program.

### How did you approach the problem?

I started by comparing vectors, hash tables, and binary search trees, looking at their run-time efficiency and memory usage. I ended up choosing a binary search tree because it allowed me to search for individual courses and print the entire course list in order without needing a separate sorting function.

This helped me understand why choosing a data structure is important and how that decision can affect the efficiency of a program.

### How did you overcome any roadblocks you encountered?

One of the things I had to work through was handling the prerequisites when loading the CSV file. Some courses had multiple prerequisites, while others had none. I also had to account for prerequisites that appeared later in the file.

I worked through these problems by breaking the program into smaller sections and testing each part before moving on. This made it easier to figure out where something was going wrong instead of trying to troubleshoot the entire program at once.

### How has your work on this project expanded your approach to designing software and developing programs?

Before this course, I didn't give as much thought to how information was stored or how the size of a program's data could affect its performance. Working with different data structures helped me understand that there can be multiple ways to solve the same problem, but some approaches are better suited for certain tasks than others.

I also have a better appreciation for planning and writing pseudocode before jumping into the actual code.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I've gotten more comfortable breaking my programs into separate functions instead of trying to handle everything in one place. I've also been paying more attention to naming variables, adding useful comments, and handling errors that users might encounter.

Something I took away from this course is that getting a program to work is only part of the process. It should also be written in a way that makes it easier to understand, troubleshoot, and make changes to later, whether I'm the one working on it or someone else is.
