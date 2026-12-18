# Music Playlist Manager

## 1. Project Overview

The **Music Playlist Manager** is a C++ console-based application developed as a Data Structures and Algorithms (DSA) project. It allows users to manage a music library, create playlists, navigate between songs, search and sort songs, and manage playback history.

The main purpose of this project is to demonstrate the practical implementation of different data structures and algorithms using C++ without relying on ready-made DSA implementations.

## 2. Project Objectives

- To understand and implement fundamental data structures.
- To apply linked lists, stacks, queues, and dynamic arrays in a practical project.
- To perform searching and sorting operations on songs.
- To understand how data structures work together in a real-world application.
- To improve problem-solving and programming skills using C++.

## 3. Group Members

| Name | Registration Number |
|---|---|
| Noor ul Aain | SP25-BED-074 |
| Noor ul Sabah | SP25-BED-074 |

**Note:** Verify both registration numbers and correct them if necessary before submitting.

## 4. Technologies Used

- Programming Language: C++
- Programming Environment: Programiz Online Compiler
- Standard: C++11
- Interface: Command-Line Interface (CLI)

## 5. Data Structures Implemented

The project uses the following data structures:

### 5.1 Singly Linked List

A singly linked list is used to maintain the music library. Each node stores song information and a pointer to the next node.

**Applications:**
- Adding songs to the library.
- Searching for songs.
- Deleting songs.
- Displaying all available songs.

### 5.2 Doubly Linked List

A doubly linked list is used to manage playlists. Each node contains song information and two pointers: one pointing to the next node and another pointing to the previous node.

**Applications:**
- Moving to the next song.
- Moving to the previous song.
- Managing playlist navigation.

### 5.3 Circular Linked List

A circular linked list is used to support repeat functionality. The last node connects back to the first node.

**Applications:**
- Repeating songs or playlist navigation.
- Returning to the beginning after reaching the last song.

### 5.4 Stack

A stack follows the Last In, First Out (LIFO) principle.

**Applications:**
- Maintaining recently played songs.
- Viewing playback history.
- Supporting undo functionality for the last deletion.

### 5.5 Queue

A queue follows the First In, First Out (FIFO) principle.

**Applications:**
- Managing the Play Next feature.
- Playing queued songs in the order they were added.

### 5.6 Dynamic Array

A dynamic array is used to store and manage playlist references. Its capacity can be increased when required.

**Applications:**
- Storing multiple playlists.
- Creating and managing playlists.
- Expanding storage when additional playlists are created.

## 6. Algorithms Implemented

### 6.1 Searching Algorithms

**Linear Search:** Searches through the song library one song at a time to find a matching title or artist.

**Binary Search:** Searches for a song by title using the divide-and-conquer approach. The data must be sorted by title before binary search is performed.

### 6.2 Sorting Algorithms

The project implements the following sorting algorithms:

- **Bubble Sort:** Repeatedly compares adjacent elements and swaps them when they are in the wrong order.
- **Selection Sort:** Finds the smallest element and places it in its correct position.
- **Insertion Sort:** Builds a sorted portion by inserting each element into its appropriate position.
- **Merge Sort:** Divides the data into smaller parts, sorts them, and merges them back together.

Songs can be sorted using attributes such as title, artist, and duration.

## 7. Main Features and Functionalities

The application provides the following functionalities:

1. Add new songs to the music library.
2. Delete songs from the library.
3. Display all available songs.
4. Create new playlists.
5. Add songs to playlists.
6. Remove songs from playlists.
7. Display playlist contents.
8. Play or select songs.
9. Move to the next song.
10. Move to the previous song.
11. Repeat playlist navigation.
12. Add songs to the Play Next queue.
13. View playback history.
14. Undo the last deletion.
15. Search songs by title or artist.
16. Sort songs using different sorting algorithms.
17. Manage multiple playlists.

## 8. How to Run the Project

### Requirements

- A C++ compiler that supports C++11.
- The project source file: `main.cpp`.

### Using a C++ Compiler

1. Download or clone the GitHub repository.
2. Open the project folder.
3. Compile the source file using:

```bash
g++ -std=c++11 main.cpp -o MusicPlaylistManager
```

4. Run the program.

**Windows:**

```bash
MusicPlaylistManager.exe
```

**Linux/macOS:**

```bash
./MusicPlaylistManager
```

### Using Programiz Online Compiler

1. Open https://www.programiz.com/cpp-programming/online-compiler/
2. Copy the source code from `main.cpp`.
3. Paste it into the online compiler.
4. Click Run.

## 9. Project Limitations

- The application uses a command-line interface rather than a graphical interface.
- It manages song information but does not play actual audio files.
- Song and playlist information is not permanently saved after the program terminates.
- The application is designed primarily for demonstrating data structures and algorithms.

## 10. Future Enhancements

The project can be improved in the future by adding:

- File handling for permanent data storage.
- A graphical user interface.
- Actual audio playback functionality.
- User accounts and personalized playlists.
- More advanced playlist recommendations.

## 11. Learning Outcomes

Through this project, we gained practical experience in:

- Implementing linked lists, stacks, queues, and dynamic arrays.
- Understanding pointers and memory management.
- Applying searching and sorting algorithms.
- Combining multiple data structures in one application.
- Developing a menu-driven C++ program.
- Solving practical problems through programming.

## 12. Repository Contents

The GitHub repository contains:

- `main.cpp` — Complete C++ source code.
- `README.md` — Project overview, objectives, data structures, algorithms, features, and execution instructions.

## 13. Conclusion

The Music Playlist Manager demonstrates how fundamental data structures and algorithms can be applied to develop a practical music management application. It combines different data structures to perform operations such as managing songs, creating playlists, navigating between songs, maintaining playback history, and searching and sorting music.

The project helped us understand the importance of selecting appropriate data structures and applying algorithms to solve real-world problems.
