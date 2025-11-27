PAN Generator in C

A simple C program that generates a PAN-like ID using:
- Random alphabets  
- A selected category letter (P, C, G, U)  
- Surname initial  
- Random 4-digit number  
- A checksum-style last letter based on the user's name  
This project is created for practicing C basics, string operations, random number generation, and modular programming.

Features

-  Generates 3 random uppercase letters (A–Z)  
-  Chooses one letter from `{P, C, G, U}`  
-  Extracts the **surname initial** from the user’s name  
-  Creates a **4-digit number** (0000–9999) with leading zeros  
-  Computes a **checksum-like final alphabet** using ASCII values  
-  Fully safe version (no `gets()`, uses `fgets()` instead)  

Example Output

Enter your full name: Nehal Parmar
Your PAN-like ID is: QWZP P0342 K

Structure:

AAA X S 1234 Z
│ │ │ │ └── Derived from name (checksum)
│ │ │ └──────── 4-digit random number
│ │ └────────────── Surname initial
│ └────────────────── One from {P, C, G, U}
└──────────────────────── First 3 random letters

---

How It Works

The PAN is built using the following functions:

- `first_three_digit()` → returns 3 random letters  
- `fourth_digit()` → random pick from `{P, C, G, U}`  
- `surname_letter()` → extracts first letter after space  
- `last_four_number()` → random 4-digit number  
- `last_digit_number()` → ASCII sum % 26 → 'A' to 'Z'

Each function handles one specific part of the PAN to keep the code modular and clean.

---

Compilation & Run

Use GCC:

```bash
gcc pan_generator.c -o pan
./pan


