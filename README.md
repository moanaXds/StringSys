# String
--------
A complete **custom String class** implemented in C++ from scratch — without using the Standard Template Library (`std::string`).  
This project re-creates the behavior of real string manipulation through **manual memory management**, **constructors**, **deep copying**, and **OOP principles**.

It’s designed to give a practical understanding of how strings actually work under the hood in C++, focusing on pointers, heap allocation, and object-oriented design.

---

## 📘 Overview

The `String` class provides a lightweight, self-contained implementation of string functionality, including:

- Creating strings dynamically
- Managing memory safely
- Performing text operations (append, insert, replace, split, etc.)
- Character-level manipulations
- Case conversion and reversal
- Substring handling and comparison
- Advanced features like palindrome checking and longest repeated substring detection

Every operation is written manually — no STL functions or C library helpers like `strlen()` or `strcpy()` are used.

---

## 🧩 Class Design

### 🔹 Core Components

| Feature | Description |
|----------|--------------|
| **Dynamic Allocation** | Memory for string data is managed using `new[]` and `delete[]`. |
| **Encapsulation** | `data` and `length` are private, ensuring safe access via public methods. |
| **Constructors** | Includes default, size-based, and copy constructors. |
| **Destructor** | Frees memory to prevent leaks. |
| **Deep Copy** | Implemented manually to avoid shallow copy issues. |

---

## ⚙️ Implemented Operations

### 🧱 Basic

- `strLength()` – returns the current string length  
- `empty()` – checks if the string is empty  
- `clear()` – resets the string  

### ✏️ Modification

- `append(const char* str)` – adds text to the end  
- `insert(int index, const char* str)` – inserts at a specific position  
- `removeChar(char c)` – removes all occurrences of a character  
- `findReplace(const char* findStr, const char* replaceStr)` – replaces substrings  

### 🔍 Searching

- `charAt(char c)` – finds index of a character  
- `substring(...)` – returns substring (with overloads)  
- `firstNonRepeatingChar()` – finds first non-repeating character  
- `longestRepeatedSubstring()` – returns the longest repeated substring  

### 🔠 Transformation

- `toUpperCase()` / `toLowerCase()`  
- `reverse()`  
- `concatenate(const String& other)`  

### 🧪 Logical

- `equals(const char* str)`  
- `equalsIgnoreCase(const char* str)`  
- `isPalindrome()`  
- `countVowels()`  

### 🧩 Utility

- `split(char delimiter, String*& resultArray)` – splits into multiple String objects  
- `getData()` – returns raw C-string  

---

