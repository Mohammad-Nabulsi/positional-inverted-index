# 🧩 Positional Inverted Index (C++)
### `MUST READ!!! to properly run the program`
This project implements a **Positional Inverted Index** — an information retrieval structure that stores the positions of terms within documents, enabling advanced phrase and proximity queries.

---

## 📁 Project Structure
Positional Inverted Index/
│
├── Makefile # Build and run automation
├── main.exe # Generated executable (after build)
├── blocks/ # SPIMI block files
├── tokens.txt # Tokenized terms input
├── src/ # Source code (.cpp / .h)
│ ├── indexer.cpp
│ ├── merger.cpp
│ ├── query_processor.cpp
│ ├── tokenizer.cpp
│ ├── utils.cpp
│ ├── normalizer.cpp
│ ├── stemmer.cpp
│ ├── headers/
│ │ ├── indexer.h
│ │ ├── porter_stemmer.h
│ │ └── ...
│ └── main.cpp
└── README.md

---

## ⚙️ Requirements
Make sure you have the following installed:
- **MinGW** (with `g++` and `mingw32-make`)
- Windows command prompt (or PowerShell)

You can check by running:
```bash
g++ --version
mingw32-make --version
🏗️ Build Instructions

From the project root (same folder as the Makefile):

mingw32-make


This will:

Compile all .cpp files inside /src

Produce an executable named main.exe in the project root

▶️ Run the Program

Run from inside the src directory context (so relative paths work properly):

mingw32-make run


✅ This command automatically:

Changes into src/

Executes ..\main.exe

Uses the correct relative paths (e.g., ../blocks/, ../tokens.txt)

Alternatively, you can manually do:

cd src
..\main.exe

🧹 Clean Build Files

To remove all object files and the executable:

mingw32-make clean

🧠 Notes

All relative paths (e.g., ../blocks/) are based on running the program from within src.

Warnings during compilation are harmless; they do not prevent the build.

If you add new .cpp files to src, the Makefile automatically includes them.