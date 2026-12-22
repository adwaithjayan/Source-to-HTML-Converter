/*
 * Student Grade Calculator
 * Demonstration for the Source to HTML Converter
 */

#include <stdio.h>

#define SUBJECTS 3
#define PASS_MARK 40
#define STUDENT_ID 0x101

typedef struct
{
    char name[32];
    int marks[SUBJECTS];
    float average;
    char grade;
} Student;

// Calculate the average marks of a student
float calculate_average(const Student *student)
{
    int total = 0;

    for (int i = 0; i < SUBJECTS; i++)
    {
        total += student->marks[i];
    }

    return (float)total / SUBJECTS;
}

// Assign a grade based on the average
char calculate_grade(float average)
{
    if (average >= 90.0)
        return 'A';
    else if (average >= 75.0)
        return 'B';
    else if (average >= 60.0)
        return 'C';
    else if (average >= PASS_MARK)
        return 'D';
    else
        return 'F';
}

int main(void)
{
    Student student = {"Alex", {85, 92, 78}, 0.0, 'F'};
    const float bonus = .5;
    int passed = 1;

    student.average = calculate_average(&student);
    student.average += bonus;
    student.grade = calculate_grade(student.average);

    for (int i = 0; i < SUBJECTS; i++)
    {
        if (student.marks[i] < PASS_MARK)
        {
            passed = 0;
            break;
        }
    }

    printf("=== Student Report ===\n");
    printf("ID      : 0x%X\n", STUDENT_ID);
    printf("Name    : %s\n", student.name);
    printf("Average : %.2f\n", student.average);
    printf("Grade   : %c\n", student.grade);

    if (passed && student.grade != 'F')
        printf("Result  : PASS\n");
    else
        printf("Result  : FAIL\n");

    // Verify HTML escaping and literal highlighting
    printf("HTML test: <code> & \"quotes\" </code>\n");
    printf("Literal test: // and /* are not comments here */\n");

    return 0;
}
