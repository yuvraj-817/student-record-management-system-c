// Develop a menu-driven Student Record Management System in C using structures and file handling to add, view, and search student records, with permanent data storage and input validation.

#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

void display_menu();

int add_student();

int view_students();

int search_student();

int add_multiple_students();

int file_close(FILE *x);

int main()
{
    int choice;
    int go_to_main_menu = 1;

    do
    {
        display_menu();

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n\n");

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            continue;
        }

        if (choice < 1 || choice > 5)
        {
            printf("Input Out of Range!!\n\n");

            continue;
        }

        if (choice == 5)
        {
            printf("Exiting....\n");

            return 0;
        }

        switch (choice)
        {
        case 1:
        {
            if (add_student() != 0)
            {
                return 1;
            }

            break;
        }

        case 2:
        {
            if (view_students() != 0)
            {
                return 1;
            }

            break;
        }

        case 3:
        {
            if (search_student() != 0)
            {
                return 1;
            }

            break;
        }

        case 4:
        {
            if (add_multiple_students() != 0)
            {
                return 1;
            }

            break;
        }

        default:
            break;
        }

        int try_again = 0;

        do
        {
            printf("Do you want to Go to Menu (Yes - 1 /No - 0) : ");

            if (scanf("%d", &go_to_main_menu) != 1)
            {
                printf("Invalid input!\n\n");

                int ch;

                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }

                try_again = 1;

                continue;
            }

            if (go_to_main_menu != 0 && go_to_main_menu != 1)
            {
                printf("Invalid Input!!!\n\n");

                try_again = 1;

                continue;
            }

        } while (try_again);

    } while (go_to_main_menu);

    return 0;
}

void display_menu()
{

    printf("OPTIONS : \n");
    printf("1. Add a Student Record\n");
    printf("2. View all Students records\n");
    printf("3. Search for a student using their roll number\n");
    printf("4. Add multiple records without deleting existing ones\n");
    printf("5. Exit\n");
    printf("========================================\n");
    printf("Enter choice : ");
}

int add_student()
{

    FILE *ptr = NULL;

    struct Student s;

    int temp_roll_no;

    int found = 0;

    ptr = fopen("student_record.txt", "a+");

    if (ptr == NULL)
    {
        printf("Unable to open or create the file!!\n\n");

        return 1;
    }

    printf("Enter the Following Datails : \n");

    printf("Roll Number of the student : ");

    if (scanf("%d", &temp_roll_no) != 1)
    {

        printf("Invalid Input!!!\n\n");

        if (file_close(ptr) != 0)
        {
            return 1;
        }

        return 1;
    }

    if (temp_roll_no <= 0)
    {
        printf("Roll number can't be Negative or equal to 0.\n\n");

        if (file_close(ptr) != 0)
        {
            return 1;
        }

        return 0;
    }

    while (fscanf(ptr, "%d|%49[^|]|%f", &s.roll, s.name, &s.marks) == 3)
    {
        if (s.roll == temp_roll_no)
        {

            found = 1;

            printf("ERROR : Roll number already exist!!!\n\n");

            if (file_close(ptr) != 0)
            {
                return 1;
            }

            return 0;
        }
    }

    if (found == 0)
    {
        s.roll = temp_roll_no;

        printf("Enter name of the student : ");

        if (scanf(" %49[^\n]", s.name) != 1)
        {

            printf("Invalid Input!!!\n\n");

            if (file_close(ptr) != 0)
            {
                return 1;
            }

            return 1;
        }

        printf("Enter marks of the student : ");

        if (scanf("%f", &s.marks) != 1)
        {

            printf("Invalid Input!!!\n\n");

            if (file_close(ptr) != 0)
            {
                return 1;
            }

            return 1;
        }

        if (s.marks > 100 || s.marks < 0)
        {
            printf("Marks can't be Negative or Greater than 100.\n\n");

            if (file_close(ptr) != 0)
            {
                return 1;
            }

            return 0;
        }

        if (fprintf(ptr, "%d|%s|%.2f\n", s.roll, s.name, s.marks) < 0)
        {
            printf("File writing unsuccessful!!!\n\n");

            if (file_close(ptr) != 0)
            {
                return 1;
            }

            return 1;
        }
    }

    if (file_close(ptr) != 0)
    {
        return 1;
    }

    printf("Student Record Added Successfully.\n\n");

    return 0;
}

int view_students()
{

    FILE *ptr = NULL;

    int ch;

    ptr = fopen("student_record.txt", "r");

    if (ptr == NULL)
    {
        printf("Unable to open file!!!\n\n");

        return 1;
    }

    ch = fgetc(ptr);

    if (ch == EOF)
    {
        printf("No records available.\n\n");

        if (file_close(ptr) != 0)
        {
            return 1;
        }

        return 0;
    }

    rewind(ptr);

    while ((ch = fgetc(ptr)) != EOF)
    {
        printf("%c", ch);
    }

    if (file_close(ptr) != 0)
    {
        return 1;
    }

    return 0;
}

int search_student()
{
    FILE *ptr = NULL;

    struct Student s;

    ptr = fopen("student_record.txt", "r");

    if (ptr == NULL)
    {
        printf("Unable to open file!!\n\n");

        return 1;
    }

    int ch = fgetc(ptr);

    if (ch == EOF)
    {
        printf("No records available.\n\n");

        if (file_close(ptr) != 0)
        {
            return 1;
        }

        return 0;
    }

    rewind(ptr);

    int user_input;

    printf("Enter the roll number of the student : ");

    if (scanf("%d", &user_input) != 1)
    {

        printf("Invalid Input!!!\n\n");

        if (file_close(ptr) != 0)
        {
            return 1;
        }

        return 1;
    }

    int found = 0;

    while (fscanf(ptr, "%d|%49[^|]|%f", &s.roll, s.name, &s.marks) == 3)
    {
        if (s.roll == user_input)
        {
            printf("Student Record Found : \n");
            printf("Roll Number : %d\n", s.roll);
            printf("Name : %s\n", s.name);
            printf("Marks : %.2f\n", s.marks);

            found = 1;

            break;
        }
    }

    if (found == 0)
    {
        printf("Unable to found student record!!!\n\n");
    }

    if (file_close(ptr) != 0)
    {
        return 1;
    }

    return 0;
}

int add_multiple_students()
{

    FILE *ptr = NULL;

    struct Student s;

    int i;

    int no_of_students;

    int temp_roll_no;

    printf("Number of students : ");

    if (scanf("%d", &no_of_students) != 1)
    {

        printf("Invalid Input!!!\n\n");

        return 1;
    }

    if (no_of_students < 1)
    {
        printf("Can't accept this input!!!\n\n");

        return 0;
    }

    ptr = fopen("student_record.txt", "a+");

    if (ptr == NULL)
    {
        printf("Unable to create or open the file!!!\n\n");

        return 1;
    }

    for (i = 1; i <= no_of_students; i++)
    {
        int found = 0;
        while (1)
        {

            found = 0;

            rewind(ptr);

            printf("Enter roll number of student %d : ", i);

            if (scanf("%d", &temp_roll_no) != 1)
            {

                printf("Invalid Input!!!\n\n");

                int ch;

                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }

                continue;
            }

            if (temp_roll_no <= 0)
            {
                printf("Roll number can't be Negative or rqual to 0.\n\n");

                continue;
            }

            while (fscanf(ptr, "%d|%49[^|]|%f", &s.roll, s.name, &s.marks) == 3)
            {
                if (s.roll == temp_roll_no)
                {

                    printf("ERROR : Roll number already exist!!!\n\n");

                    found = 1;

                    break;
                }
            }

            if (found)
            {
                continue;
            }

            break;
        }

        if (found == 0)
        {
            s.roll = temp_roll_no;

            printf("Enter name of student %d : ", i);

            if (scanf(" %49[^\n]", s.name) != 1)
            {

                printf("Invalid Input!!!\n\n");

                if (file_close(ptr) != 0)
                {
                    return 1;
                }

                return 1;
            }

            printf("Enter marks of student %d : ", i);

            if (scanf("%f", &s.marks) != 1)
            {

                printf("Invalid Input!!!\n\n");

                if (file_close(ptr) != 0)
                {
                    return 1;
                }

                return 1;
            }

            if (s.marks > 100 || s.marks < 0)
            {
                printf("Marks can't be Negative or Greater than 100.\n\n");

                if (file_close(ptr) != 0)
                {
                    return 1;
                }

                return 0;
            }

            if (fprintf(ptr, "%d|%s|%.2f\n", s.roll, s.name, s.marks) < 0)
            {
                printf("File writing unsuccessful!!!\n\n");

                if (file_close(ptr) != 0)
                {
                    return 1;
                }

                return 1;
            }
        }
    }

    if (file_close(ptr) != 0)
    {
        return 1;
    }

    printf("Student Records Added Successfully.\n\n");

    return 0;
}

int file_close(FILE *x)
{

    if (fclose(x) != 0)
    {
        return 1;
    }

    return 0;
}