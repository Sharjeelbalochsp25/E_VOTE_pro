# 🗳️ Voting System in C++

A console-based voting system built in C++ that simulates an election process with **voter registration, CNIC validation, candidate management, and admin controls**. This project demonstrates object-oriented programming concepts such as inheritance, exception handling, file persistence, and input validation.

---

## 🚀 Features

- **Voter Registration**
  - Collects name, age, and CNIC.
  - Validates CNIC (must be 13 digits, numeric, and unique).
  - Ensures age is 18 or above.

- **Candidate Management**
  - Admin can add new candidates with ID, name, party, password, and experience.
  - Candidate votes are tracked and persisted across runs.

- **Voting Process**
  - Voters can view candidates and cast a vote.
  - CNIC is stored to prevent duplicate voting.

- **Admin Controls**
  - View election results with vote counts.
  - Add new candidates.
  - Reset votes for a fresh election cycle (optional extension).

- **File Persistence**
  - Candidate data stored in `candidates.dat`.
  - Voted CNICs stored in `voted_cnic.txt`.

---

## 🛠️ Technologies Used

- **C++ Standard Library**
  - `<iostream>` for input/output
  - `<fstream>` for file handling
  - `<string>` for string manipulation
  - `<cctype>` for character validation
- **Object-Oriented Programming**
  - Abstract base class `User`
  - Derived classes `Candidate` and `Admin`
  - Encapsulation of CNIC handling and file operations

---

## 📂 Project Structure

---

## ▶️ How to Run

1. Clone the repository:
   ```bash
   git clone https://github.com/Sharjeelbalochsp25/E_VOTE_pro.git
   cd E_VOTE_pro

   1) Voter
2) Admin
3) Exit


Enter Name: Sharjeel
Enter Age: 22
Enter CNIC (13 digits): 1234567890123
--- Candidates ---
1) Candidate: Imran Khan | Party: PTI | Experience: 5 years
2) Candidate: Nawaz Sharif | Party: PMLN | Experience: 4 years
3) Candidate: Bilawal Bhutto | Party: PPP | Experience: 3 years
Choose candidate: 1
Vote recorded successfully!

📌 Future Improvements
Encrypt admin passwords

Use JSON or binary files for more reliable persistence

Add multiple admin accounts with role-based access

Implement a GUI version with Qt or SFML
   
