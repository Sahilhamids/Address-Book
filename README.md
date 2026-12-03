<p align="center">
  <img src="./assets/banner.svg" alt="Address Book Banner" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white" alt="Language: C" />
  <img src="https://img.shields.io/badge/Compiler-GCC-22272e?style=flat-square&logo=gnu&logoColor=white" alt="Compiler: GCC" />
  <img src="https://img.shields.io/badge/Build-Makefile-34d399?style=flat-square" alt="Build: Makefile" />
  <img src="https://img.shields.io/badge/Storage-CSV-38bdf8?style=flat-square" alt="Storage: CSV" />
</p>

A lightweight console-based **Address Book** application written in C with strict input validation, tabular output, and automatic CSV file persistence.

---

## Features

| Option | Action | Details |
| :---: | :--- | :--- |
| **1** | **Add contacts** | Validates name, unique 10-digit phone, unique `.com` email, and address |
| **2** | **Display contacts** | Shows all contacts in a formatted table (unsorted or sorted A–Z by name) |
| **3** | **Search contact** | Search existing contacts by name, phone number, or email |
| **4** | **Delete contacts** | Delete a single contact or clear all stored contacts |
| **5** | **Update contact** | Edit name, phone number, or email of an existing contact |
| **6** | **Save & Exit** | Persists all contacts to `data/contacts.csv` before exiting |

---

## Quick Start (WSL / Linux)

```bash
# 1. Clone the repository
git clone https://github.com/Sahilhamids/Address-Book.git
cd Address-Book

# 2. Build addressBook.out
make

# 3. Run the application
make run
```

Other commands:

```bash
make clean    # Remove addressBook.out
./addressBook.out
```

> **Note:** Always run from the project root so `data/contacts.csv` resolves correctly.

---

## Project Structure

```text
addressBook/
├── Makefile            # Build, run, and clean rules (outputs addressBook.out)
├── include/
│   ├── contact.h       # Contact struct, MAX_CONTACTS (100), and function prototypes
│   └── file.h          # File I/O declarations
├── src/
│   ├── main.c          # Entry point and interactive menu loop
│   ├── contact.c       # CRUD operations, sorting, and input validation
│   └── file.c          # CSV load and save routines
└── data/
    └── contacts.csv    # Persistent storage (#<count> header + CSV rows)
```

---

## CSV Storage Format

Contacts are stored in `data/contacts.csv` with a `#<count>` header on the first line:

```csv
#2
Alice,9876543210,alice@gmail.com,Mumbai
Bob,9123456789,bob_k@gmail.com,Pune
```

---

## Author

**Sahil Hamid Shaikh** — Batch `26022D` | Roll No `26022_283`
