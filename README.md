# Ensea in the Schell
Collaborators : Paul NOEL and Lucie PANOSSIAN

## Question 1: Welcome message and prompt

<img width="804" height="70" alt="image" src="https://github.com/user-attachments/assets/e0ec92c4-6656-4e71-8769-3ebb42d86ae8" />

The welcome message appears in the terminal as expected!

## Question 2: Request
<img width="810" height="162" alt="image" src="https://github.com/user-attachments/assets/1fdaddf7-5238-4a42-a067-eb4cf4ef6166" />

## Question 3: 

<img width="866" height="629" alt="image" src="https://github.com/user-attachments/assets/a3359d53-33f3-47dd-95e4-cf2f029c0b0d" />
We can't fool our user.
First, we program a message so that the user knows that he has been kicked out of the Ensea Shell.
Also, instead of breaking for some cases in the while loop, we write 'return EXIT_SUCCESS'.

## Question 4:

<img width="866" height="629" alt="image" src="https://github.com/user-attachments/assets/452004df-0a9c-4535-963d-723747bc1f92" />
To observe the [sign:9], we had to open a second terminal and type kill -9 in it.

## Question 5:

<img width="866" height="629" alt="image" src="https://github.com/user-attachments/assets/d072b9fb-297c-4a95-bc78-52d00de04f96" />

The showed time for the 'cat' program is the time during which it runs, before we kill it in another terminal.

## Question 6:

<img width="866" height="629" alt="image" src="https://github.com/user-attachments/assets/972908e2-88cf-4ed9-8016-80691b7f522d" />

After launching ./enseash, ls -a works properly (showing hidden files), which confirms that commands with arguments are passed correctly to execvp. pwd runs as expected too, the prompt updates with the exit code (exit:0) and execution time (3ms, 10ms).

## Question 7:

<img width="866" height="761" alt="image" src="https://github.com/user-attachments/assets/5df044bb-d9b6-459a-a91d-6a2660d7e977" />

Q7.c compiles cleanly. In ./enseash, ls > bla.txt creates a file and redirects the output (with cat bla.txt).
wc < bla.txt reads from that file properly (15 15 89). Both return exit:0.

## Question 8:

<img width="866" height="761" alt="image" src="https://github.com/user-attachments/assets/fa990c4b-43ba-4d69-9143-458fb5ffbf5b" />

In ./enseash, ls | wc -l correctly pipes the output of ls to wc -l and prints 14 with exit:0|4ms (there are 14 files in the folder).
