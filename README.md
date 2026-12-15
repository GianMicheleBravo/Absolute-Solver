# Absolute-Solver
Overwrite every file within a directory (and its subdirectories) recursively, making then unrecoverable. Within this documentation, we refer to this as "solving" the file/directory, following the Murder Drones show that inspired this script. This tool is meant as a way prank your friends and/or to help you learn how computers work, not as a secure application or malware.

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

## The aftermath

After solving, the directory looks almost the same. The only visual difference, from this screenshot, is that the file manager cannot visualize the image ```JcJenson_logo.png```. When we attempt to open the image, we also get an error. Why is that?
<img width="597" height="363" alt="image" src="https://github.com/user-attachments/assets/4936ec20-c3aa-49e9-8d33-d2f31f1094f1" />

<img width="404" height="420" alt="image" src="https://github.com/user-attachments/assets/151d29f5-47cd-4b2b-b028-c2a3cd569485" />

Let us **open the image with a text editor** to try understanding it better. How can a text editor read an image? Well, on your computer, the image is just a sequence of bytes. The text editor, when given these image, interprets these bytes as letters, numbers, and other symbols (for example, using an [ASCII](https://en.wikipedia.org/wiki/ASCII) table). Usually, the bytes within an image are nonsensical when interpreted like this. However, for the image our program "solved," they instead contain a message.

<img width="1008" height="602" alt="image" src="https://github.com/user-attachments/assets/a9190568-f9e4-48f8-8053-6bf64d61783f" />

The bytes are now a "message," defined in the source code, repeated over and over again for the 110.6 kB that ```JcJenson_logo.png``` contains. We didn't delete the file, we **replaced what the file contains.** This means that the file cannot be simply recovered from the trash as we never put it in the trash in the first place. The same is true for all other files in the directory, feel free to check for yourself :]

## Hyper parameters:

The program has five hyper-parameters, defined at the start of the source code.

<img width="922" height="151" alt="image" src="https://github.com/user-attachments/assets/69641632-fcec-4caf-85d9-40e912e99828" />

You can modify them yourself before compilation. Here is what each of them does 
- ```MONOLOGUE```: whether the program should print all files within the directory that it would solve, without actually solving them. Set this to ```0``` if you do not want this (default), to any other whole number otherwise.
- ```GO_THROUGH_WITH_IT```: whether the program should actually overwrite all files within the directory.  Set this to ```0``` if you do not want this, to any other whole number otherwise (default ```1```).
- ```SOLVE_SELF_IN_THE_END```: whether the program should solve itself (the compiled file, not the source code) at the end of the program. Note that many modern systems do not allow for a program to overwrite itself at runtime, and this often fails with a segmentation fault. Set this to ```0``` if you do not want this (default), to any other whole number otherwise.
- ```MAX_FILE_LENGTH_BYTES```: the maximum number of bytes that the solver will attempt to overwrite for each file. Default ```100000000``` (100 million). This number prevents the program from continuing forever on every single file.
- ```OVERWRITE_MESSAGE```: the message to overwrite the original files with, which is repeated over and over again. Default ```"absolute_solver_was_here_:]_"```. Set this to whatever message you want to send to those looking at the aftermath of their directory.

## Notes:

1. It is not necessary to compile ```absolute_solver.c``` in the directory that you intend to solve. The compiled script can be put and run into any directory without modification. However, by compiling it within the directory you want to solve, you also overwrite the source code when you run the program. In case you use this script in your friend's computer, it means that your friend will not have a copy of the absolute solver to use against you afterwards.
3. There is **no guarantee** that the absolute solver actually overwrites the bytes that the older files were using. On modern file systems, you are not the one choosing where on the disk/SSD memory a file is written. As such, the raw bytes that made up the files you solved, such as ```JcJenson_logo.png```, may still be in your computer's memory. They are no longer associated with any file path however, making it difficult to recover them, if nothing else on the computer hasn't already overwritten those raw bytes.
