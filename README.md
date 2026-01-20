# 🧭 A* Pathfinding Algorithm in C++

## 📌 Overview
This project is a **C++ implementation of the A\* (A-Star) pathfinding algorithm** on a 2D grid.  
The program generates a grid with **random obstacles**, identifies a **start (S)** and **goal (G)** position, and computes the **shortest path** using the **Manhattan distance heuristic**.

The final path is displayed in the console using `*` symbols.

---

## 🎯 Objectives
- Implement A* search algorithm from scratch
- Understand heuristic-based pathfinding
- Visualize shortest path on a grid
- Handle obstacles and boundary conditions

---

## 🧠 Algorithm Used
- **Algorithm:** A* (A-Star)
- **Heuristic:** Manhattan Distance  
- **Movement:** 4-directional (Up, Down, Left, Right)

### Cost Function
f(n) = g(n) + h(n)
Where:
- `g(n)` → cost from start to current node
- `h(n)` → heuristic estimate to goal

---

## 🏗️ Code Structure & Design

### Grid Representation
- `.` → Empty cell  
- `#` → Obstacle  
- `S` → Start  
- `G` → Goal  
- `*` → Final shortest path  

Grid size:
Rows: 10
Columns: 20

---

### Node Structure
```cpp
struct Node {
    int r, c;       // row and column
    int g, h;       // cost and heuristic
    Node* parent;   // backtracking
};

User Input (Obstacle Count)
        ↓
Random Grid Generation
        ↓
Start & Goal Placement
        ↓
A* Search Execution
        ↓
Path Backtracking
        ↓
Final Grid Output

