# Smart Autocomplete & Intelligent Spell Correction

A beginner-friendly DAA project with a web interface, Node.js server, and C++17 algorithm backend.

## Requirements
- Windows 10/11
- Node.js installed
- MSYS2 UCRT64 GCC compiler installed and available in PATH

## Run on Windows
1. Open this folder in VS Code.
2. Open Terminal > New Terminal.
3. Compile the C++ program:
   ```powershell
   g++ -std=c++17 main.cpp -o smartspell.exe
   ```
4. Start the web server:
   ```powershell
   node server.js
   ```
5. Open `http://localhost:3000` in Chrome.

## Try these inputs
- Autocomplete: `pro`, `app`, `comp`, `stud`
- Spell correction: `aplle`, `studnt`, `pythn`

## DAA concepts
- Trie: stores words and finds a prefix efficiently.
- DFS: visits words below the matched Trie prefix.
- Dynamic Programming: computes Levenshtein edit distance.
- Sorting and frequency ranking: orders the suggestions.
- Hash table: stores child links and word frequencies.

## Note
This is a demonstration project with a small built-in dictionary. It is intended for learning and can be extended with a larger dictionary, sentence-level correction, and performance measurements.
