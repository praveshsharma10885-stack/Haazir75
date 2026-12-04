# Student Attendance Predictor

## Why I built this

I'm Naitik. Exams were coming up, and my friend Samaksh had already missed quite a few classes. He wanted more time to study, but he also needed 75% attendance in each subject. We had two questions. Where his attendance had dropped below 75%, how many classes did he need to attend in a row? Where he was above 75%, could he skip a class to revise and still meet the target?

I built this little C program for him. Enter the classes held and attended for each subject, and it works out both numbers. After each class, you can update the counts and plan the next one.

## Build and run

From the repository directory, use a C99 compiler such as GCC.

**Windows (PowerShell)**

```powershell
gcc -std=c99 -Wall -Wextra -O2 attendance.c -o attendance.exe
.\attendance.exe
```

**Linux or macOS**

```sh
cc -std=c99 -Wall -Wextra -O2 attendance.c -o attendance
./attendance
```

## Try a prediction

1. Choose **1** to add Mathematics with **20** total classes and **16** attended.
2. Choose **2** to see **80.00%** attendance.
3. Choose **3** to see that you can miss **1** class. Missing two would bring attendance down to 16/22, or 72.73%.
4. Choose **5** and add **2** classes held and **0** attended. Choose **4** to see that attending the next **2** classes brings you back to 18/24, exactly 75%.

Track up to 20 subjects per session. Closing the program clears the in-memory records.

## Optional charts

Menu option **6** writes the current records to `subjects.csv` and opens two figures. A bar chart compares attendance with the 75% target. A doughnut chart for each subject shows the percentage and the counts of present and absent classes. It replaces the CSV each time. To use this option, install Python 3 with the `python` command on your PATH and run the following from the repository directory.

```sh
python -m pip install "matplotlib>=3.5"
```

To chart an existing export, run `python plot_attendance.py "path/to/subjects.csv"`.

The other menu options require only the compiled C program.

