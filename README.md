# Time Complexity Analyzer

A web-based tool that analyzes C++ code and estimates the time complexity of algorithms by examining loop structures, recursion patterns, and logarithmic operations.

## Project Overview

The Time Complexity Analyzer allows users to input C++ code through a web interface and automatically determine the estimated Big-O time complexity.

The system works by analyzing:
- Loop depth
- Logarithmic operations (e.g., binary search style loops)
- Recursive function calls

The result is then displayed on the web interface.

---

## Features

- Detects nested loops
- Identifies logarithmic patterns
- Basic recursion detection
- Simple web interface for code input
- Automatic complexity estimation
- Backend execution using Python and C++

---

## Tech Stack

Frontend:
- HTML
- CSS
- JavaScript

Backend:
- Python (Flask)

Analyzer Engine:
- C++

---

## Project Structure

time-complexity-analyzer
│
├── backend
│   ├── analyzer.cpp
│   ├── analyzer.exe
│   └── server.py
│
├── frontend
│   ├── index.html
│   └── style.css
│
└── temp
    └── code.cpp


---

## How It Works

1. User enters C++ code in the web interface.
2. The frontend sends the code to the Flask backend.
3. The backend stores the code in a temporary file.
4. The C++ analyzer reads the file and analyzes loop depth, recursion, and logarithmic patterns.
5. The estimated time complexity is returned to the frontend and displayed to the user.

---
