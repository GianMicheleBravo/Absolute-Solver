# Absolute-Solver
Overwrite every file within a directory recursively, making it unrecoverable. Inspired by the absolute solver of the Murder Drones show.

## Usage:
1. Have a way to compile and execute C code on your computer.
2. Open the directory that you want to solve 

<img width="597" height="364" alt="image" src="https://github.com/user-attachments/assets/fb73b9d6-294a-46da-b94a-19e5192f500c" />


4. Put the absolute solver source code into the directory

<img width="597" height="363" alt="image" src="https://github.com/user-attachments/assets/a387ff95-e57e-41be-a33b-9cf980726e24" />


5. Open the terminal into that directory

<img width="597" height="363" alt="image" src="https://github.com/user-attachments/assets/f0fd2e85-50f5-4ddf-b6c8-69c945bd723a" />

<img width="748" height="486" alt="image" src="https://github.com/user-attachments/assets/41ebe7bf-0f33-4200-b195-ecd0bee61912" />

6. Compile the absolute solver using your C compiler of choice. **The compiled script must be named** ```absolute_solver```**, so that the program knows to not attempt overwriting itself at runtime (before appropriate time).** In my case, I use the ```gcc``` compiler. The compilation command is then
```gcc absolute_solver.c -o absolute_solver```.

<img width="748" height="486" alt="image" src="https://github.com/user-attachments/assets/514c4193-a23f-478e-a84a-682044078f4d" />

This creates a new file within the directory.

<img width="597" height="363" alt="image" src="https://github.com/user-attachments/assets/503792f4-2fdd-47ae-816d-b97f877cd302" />

8. Run the solver using the ```./absolute_solver``` command

<img width="748" height="486" alt="image" src="https://github.com/user-attachments/assets/fdfb3501-f479-4d76-812e-0d7d326ddc14" />

