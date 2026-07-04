# ATM Simulator in C

A modular **ATM (Automated Teller Machine)** simulator developed in **C** as a learning project focused on software organization, file handling, and basic banking operations.

The project follows a modular architecture by separating declarations (`.h`) and implementations (`.c`), making the code easier to maintain and extend.

## Features

* Account creation and management
* PIN-based authentication
* Deposits and withdrawals
* Money transfers between accounts
* Time-expiring OTP (One-Time Password) generation
* Persistent storage using binary files (`fwrite` / `fread`)
* Modular project structure (`.h` / `.c`)

## Technologies

* C
* GCC
* Binary file handling
* Standard C Library (`stdio.h`, `string.h`, `time.h`, `stdbool.h`, etc.)

## Concepts Practiced

This project was mainly built to reinforce fundamental programming concepts, including:

* Modular programming
* Structures (`struct`)
* Arrays of structures
* Pointers
* Function decomposition
* Header files (`.h`)
* Source files (`.c`)
* Binary file persistence
* Authentication logic
* Basic data validation
* Project organization

## Project Structure

```
ATM/
│── ATM.c
│── diseno_de_cuenta.c
│── diseno_de_cuenta.h
│── movimientos.c
│── movimientos.h
│── OTP.c
│── OTP.h
│── cuentas.db
```

## Compilation

Compile the project with GCC:

```bash
gcc ATM.c diseno_de_cuenta.c movimientos.c OTP.c -o ATM.exe
```

Run the executable:

```powershell
.\ATM.exe
```

## What I Learned

During the development of this project I learned how to:

* Organize medium-sized C projects into multiple source files.
* Use header files to separate declarations from implementations.
* Work with binary files for persistent data storage.
* Manage user authentication with PIN validation.
* Design reusable functions instead of placing all logic inside `main()`.
* Compile and link multiple C source files using GCC.
* Build more maintainable code through modularization.

## Future Improvements

Some features planned for future versions include:

* Transaction history viewer
* Better error handling
* Improved user interface
* Data encryption for sensitive information
* Unit testing
* Cross-platform compatibility

## Next Learning Project

After completing this ATM simulator, the next planned project is a **basic physics simulator**.

The objective is to implement mathematical and physical models to simulate real-world behaviors such as motion, gravity, collisions, and other mechanics while continuing to improve software architecture and problem-solving skills.
