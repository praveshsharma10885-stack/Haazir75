#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_SUBJECTS 20

struct subject
{
    char name[50];
    int attended;
    int total;
};

// Function prototypes
void addSubject(struct subject subjects[], int *count);
void showAttendance(struct subject subjects[], int count);
int safeBunks(int attended, int total);
int recoveryClasses(int attended, int total);
void updateAttendance(struct subject subjects[], int count);
void showGraph(struct subject subjects[], int count);
void clearInput(void);

int main(void)
{
    struct subject subjects[MAX_SUBJECTS];
    int count = 0;
    int choice = 0;

    do
    {
        printf("\n########################\n");
        printf(" SMART ATTENDANCE PREDICTOR\n");
        printf("########################\n");

        printf("1. ADD SUBJECT\n");
        printf("2. VIEW ATTENDANCE\n");
        printf("3. SAFE BUNK PREDICTION\n");
        printf("4. ATTENDANCE RECOVERY PREDICTOR\n");
        printf("5. UPDATE ATTENDANCE\n");
        printf("6. SHOW GRAPH (matplotlib)\n");
        printf("7. EXIT\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin) || ferror(stdin)) return 0;
            printf("Invalid input! Enter a number.\n");
            clearInput();
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                addSubject(subjects, &count);
                break;
            }

            case 2:
            {
                showAttendance(subjects, count);
                break;
            }

            case 3:
            {
                if (count == 0)
                {
                    printf("No subjects available!\n");
                    break;
                }

                for (int i = 0; i < count; i++)
                {
                    int bunks = safeBunks(
                        subjects[i].attended,
                        subjects[i].total
                    );

                    printf("\nSubject: %s\n", subjects[i].name);
                    printf("Maximum safe bunks: %d\n", bunks);
                }
                break;
            }

            case 4:
            {
                if (count == 0)
                {
                    printf("No subjects available!\n");
                    break;
                }

                for (int i = 0; i < count; i++)
                {
                    long long recovery = recoveryClasses(
                        subjects[i].attended,
                        subjects[i].total
                    );

                    printf("\nSubject: %s\n", subjects[i].name);
                    printf("Classes required for 75%%: %lld\n", recovery);
                }
                break;
            }

            case 5:
            {
                updateAttendance(subjects, count);
                break;
            }

            case 6:
            {
                showGraph(subjects, count);
                break;
            }

            case 7:
            {
                printf("\nThank you for using Smart Attendance Predictor!\n");
                break;
            }

            default:
            {
                printf("\nInvalid choice! Please try again.\n");
            }
        }

    } while (choice != 7);

    return 0;
}

// Clear invalid input from the input buffer
void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

// Add a new subject
void addSubject(struct subject subjects[], int *count)
{
    if (*count >= MAX_SUBJECTS)
    {
        printf("Subjects limit reached!\n");
        return;
    }

    printf("Enter subject name: ");

    if (scanf(" %49[^\n]", subjects[*count].name) != 1)
    {
        printf("Invalid subject name!\n");
        clearInput();
        return;
    }

    printf("Enter total classes: ");

    if (scanf("%d", &subjects[*count].total) != 1)
    {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    printf("Enter attended classes: ");

    if (scanf("%d", &subjects[*count].attended) != 1)
    {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    if (subjects[*count].total <= 0 ||
        subjects[*count].attended < 0 ||
        subjects[*count].attended > subjects[*count].total)
    {
        printf("Invalid attendance data!\n");
        return;
    }

    (*count)++;

    printf("Subject added!\n");
}

// Calculate attendance percentage
void showAttendance(struct subject subjects[], int count)
{
    float percentage;

    if (count == 0)
    {
        printf("No subjects available!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        percentage = (subjects[i].attended * 100.0) /
                     subjects[i].total;

        printf("\nSubject: %s\n", subjects[i].name);
        printf("Total classes: %d\n", subjects[i].total);
        printf("Attended classes: %d\n", subjects[i].attended);
        printf("Attendance Percentage: %.2f%%\n", percentage);
    }
}

// Calculate safe bunks while maintaining 75%
int safeBunks(int attended, int total)
{
    long long margin = 4LL * attended - 3LL * total;
    return margin > 0 ? (int)(margin / 3) : 0;
}

// Calculate classes required to reach 75%
int recoveryClasses(int attended, int total)
{
    long long deficit = 3LL * total - 4LL * attended;
    return deficit > 0 ? deficit : 0;
}

// Update attendance of an existing subject
void updateAttendance(struct subject subjects[], int count)
{
    int choice, index;
    int newtotal, newAttended;

    if (count == 0)
    {
        printf("No subjects available!\n");
        return;
    }

    printf("\nAvailable subjects:\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d. %s\n", i + 1, subjects[i].name);
    }

    printf("Enter subject number: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    if (choice < 1 || choice > count)
    {
        printf("Invalid subject number!\n");
        return;
    }

    index = choice - 1;

    printf("Enter additional total classes: ");

    if (scanf("%d", &newtotal) != 1)
    {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    printf("Enter additional attended classes: ");

    if (scanf("%d", &newAttended) != 1)
    {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    if (newtotal < 0 ||
        newAttended < 0 ||
        newAttended > newtotal)
    {
        printf("Invalid attendance data!\n");
        return;
    }

    if (newtotal > INT_MAX - subjects[index].total ||
        newAttended > INT_MAX - subjects[index].attended)
    {
        printf("Attendance values are too large!\n");
        return;
    }

    subjects[index].total += newtotal;
    subjects[index].attended += newAttended;

    printf("\nAttendance updated successfully!\n");
}

void showGraph(struct subject subjects[], int count)
{
    FILE *fp;
    int i;
    int status;

    if (count == 0)
    {
        printf("No subjects available! Add a subject first.\n");
        return;
    }

    fp = fopen("subjects.csv", "w");
    if (!fp)
    {
        printf("Error: could not write subjects.csv.\n");
        return;
    }

    fprintf(fp, "name,attended,total\n");
    for (i = 0; i < count; i++)
    {
        fputc('"', fp);
        for (const char *p = subjects[i].name; *p; ++p)
        {
            if (*p == '"') fputc('"', fp);
            fputc(*p, fp);
        }
        fprintf(fp, "\",%d,%d\n", subjects[i].attended, subjects[i].total);
    }
    fclose(fp);

    printf("Opening matplotlib charts...\n");
    status = system("python plot_attendance.py");
    if (status != 0)
    {
        printf("Could not open the chart. Run from the repository directory.\n");
        printf("Check: python plot_attendance.py\n");
        printf("Install: pip install matplotlib\n");
    }
}
