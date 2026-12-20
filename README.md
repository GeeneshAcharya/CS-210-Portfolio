# Corner Grocer Item-Tracking Application (CS-210 Portfolio Artifact)

**Author:** Geenesh Acharya  
**Course:** CS-210 Programming Languages  
**Institution:** Southern New Hampshire University  
**Instructor:** Professor Richard Foster  

---

### **Project Summary and Problem Solved**
The Corner Grocer item-tracking application was developed to analyze daily purchase records generated from store opening to closing. The Corner Grocer needed to rearrange their produce section based on customer purchasing frequency. This C++ application reads chronological transaction logs from an input file (`CS210_Project_Three_Input_File.txt`), calculates item frequencies using an associative container (`std::map`), automatically generates a backup data file (`frequency.dat`), and provides an interactive console menu allowing store managers to search individual items, view a comprehensive frequency list, and analyze purchase trends via a visual text-based histogram.

### **What I Did Particularly Well**
* **Data Structure Selection:** Successfully utilized `std::map<string, int>` to automatically store unique items in alphabetical order with $O(\log n)$ lookup and insertion efficiency.
* **Automated Data Backup:** Implemented automated file generation (`frequency.dat`) at application startup without requiring user intervention.
* **Input Validation & Robustness:** Implemented strict `try/catch` and stream validation (`cin.fail()`, `cin.clear()`, `cin.ignore()`) to prevent infinite loops and gracefully handle invalid menu choices.
* **Case-Insensitive Search:** Built helper methods to standardize string comparisons so users can search for items regardless of capitalization.

### **Areas for Code Enhancement**
While the program functions robustly and meets all rubric and industry standards, future enhancements could include:
* **Dynamic File Loading:** Allowing the user to input a custom transaction filename via the console rather than relying on a hardcoded default filename constant.
* **Persistent History:** Implementing append operations so daily `frequency.dat` backups can accumulate historical trends across multiple weeks or months.
* **Object-Oriented Expansion:** Encapsulating file input/output operations into their own dedicated `FileHandler` class to further decouple file management from business logic.

### **Challenging Pieces and Overcoming Obstacles**
The most challenging part of this project was correctly configuring case-insensitive string lookups within the `std::map` structure to ensure that user queries (e.g., "apples", "Apples", "APPLES") matched correctly. To overcome this, I developed private helper methods (`ToLowerCaseString` and `CapitalizeFirstLetter`) that normalize input strings on the fly. As I add to my support network, I am increasingly relying on official C++ documentation (like Microsoft Learn and cppreference.com), modular class design patterns, and peer review.

### **Transferable Skills**
The skills gained from this project are highly transferable to future software engineering coursework and professional roles:
* **Associative Containers (`std::map`):** Utilizing key-value pairs for fast data retrieval and frequency counting.
* **File I/O Streams (`ifstream` and `ofstream`):** Safely opening, reading, writing, and closing text and data files.
* **Modular Architecture:** Separating code cleanly into header files (`.h`), implementation files (`.cpp`), and driver files (`main.cpp`).
* **Defensive Programming:** Anticipating invalid user inputs and preventing runtime crashes through rigorous error handling.

### **Maintainability, Readability, and Adaptability**
This program was built following strict industrial and class programming standards to ensure high maintainability and readability:
* **Modular Separation:** Code is cleanly divided into a class declaration header (`ItemTracker.h`), class implementation (`ItemTracker.cpp`), and a minimal driver (`main.cpp`).
* **Descriptive Naming:** Followed `camelCase` for public methods, `m_` prefixes for private member variables, and `UPPER_SNAKE_CASE` for global constants.
* **Documentation & Comments:** Included comprehensive top-of-file headers, function purpose descriptions, separate-line `{}` variable initialization with inline purpose comments, and closing-brace identifiers (e.g., `} // while`).
