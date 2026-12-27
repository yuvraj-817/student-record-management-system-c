// Develop a menu-driven Student Record Management System in C using structures and file handling to add, view, and search student records, with permanent data storage and input validation.

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define BUFFER_SIZE 4096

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
int change_Record();
int delete_record();
int calculate_max_width(FILE *file, int max_width[3]);
int max(int x, int y);

bool close_file(FILE *file);
bool validate_integer(char *string, int *integer);
bool validate_name(char *string, char *final_string);
bool validate_marks(char *string, float *number);

bool is_an_integer = true;
bool is_an_string = true;
bool is_a_float = true;

char buffer_string[BUFFER_SIZE];

int main()
{
    int choice;

    int user_selection = 1;

    do
    {

        do
        {
            display_menu();

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_an_integer = validate_integer(buffer_string, &choice);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

            if (is_an_integer && (choice < 1 || choice > 7))
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

        if (choice == 7)
        {
            printf("Exiting....\n");

            return 0;
        }

        switch (choice)
        {
        case 1:
        {
            if (add_student())
            {
                return 1;
            }

            break;
        }

        case 2:
        {
            if (view_students())
            {
                return 1;
            }

            break;
        }

        case 3:
        {
            if (search_student())
            {
                return 1;
            }

            break;
        }

        case 4:
        {
            if (add_multiple_students())
            {
                return 1;
            }

            break;
        }

        case 5:
        {
            if (change_Record())
            {
                return 1;
            }

            break;
        }

        case 6:
        {
            if (delete_record())
            {
                return 1;
            }
        }

        default:
            break;
        }

        do
        {
            printf("Do you want to continue calculations (Yes = 1, No = 0) : ");

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_an_integer = validate_integer(buffer_string, &user_selection);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_an_integer && user_selection != 0 && user_selection != 1)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

        printf("\n");

    } while (user_selection);

    if (!user_selection)
    {
        printf("Exiting...\n\n");
    }

    return 0;
}

void display_menu()
{

    printf("OPTIONS : \n\n");
    printf("1. Add a Student Record\n");
    printf("2. View all Students records\n");
    printf("3. Search for a student using their roll number\n");
    printf("4. Add multiple records without deleting existing ones\n");
    printf("5. Change an existing record of a student\n");
    printf("6. Delete a Student's  Record\n");
    printf("7. Exit\n");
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
        printf("ERROR: Unable to Open the file!!!\n\n");

        return 1;
    }

    printf("Enter the Following Datails : \n");

    do
    {
        printf("Roll Number of the student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temp_roll_no);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temp_roll_no < 1)
        {
            printf("Roll number can't be Negative or equal to 0.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;

            continue;
        }

        while (fscanf(ptr, "%d| %49[^|]|%f",
                      &s.roll,
                      s.name,
                      &s.marks) == 3)
        {
            if (s.roll == temp_roll_no)
            {

                found = 1;

                printf("ERROR : Roll number already exist!!!\n\n");

                is_an_integer = false;

                break;
            }
        }

    } while (!is_an_integer);

    if (found == 0)
    {
        s.roll = temp_roll_no;

        do
        {

            char buffer_student_name[50];

            printf("Enter name of the student : ");

            fgets(buffer_student_name, 50, stdin);

            is_an_string = validate_name(buffer_student_name, s.name);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

        } while (!is_an_string);

        do
        {
            printf("Enter marks of the student : ");

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_a_float = validate_marks(buffer_string, &s.marks);

            if (!is_a_float)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_a_float && (s.marks > 100 || s.marks < 0))
            {
                printf("Marks can't be Negative or Greater than 100.\n\n");

                is_a_float = false;
            }

        } while (!is_a_float);

        if (fprintf(ptr, "%d|%s|%.2f\n",
                    s.roll,
                    s.name,
                    s.marks) < 0)
        {
            printf("File writing unsuccessful!!!\n\n");

            if (!close_file(ptr))
            {
                return 1;
            }

            return 1;
        }
    }

    if (!close_file(ptr))
    {
        return 1;
    }

    printf("Student Record Added Successfully.\n\n");

    return 0;
}

int view_students()
{

    FILE *ptr = NULL;

    struct Student s;

    int digit_count;

    int total_students = 0;

    ptr = fopen("student_record.txt", "r");

    if (ptr == NULL)
    {
        printf("ERROR : Unable to open the file");

        return 1;
    }

    while (fscanf(ptr, "%d|%49[^|]|%f",
                  &s.roll,
                  s.name,
                  &s.marks) == 3)
    {
        total_students++;
    }

    rewind(ptr);

    printf("\nTotal Students : %d\n\n", total_students);

    int table_width[3];

    int total_rows = calculate_max_width(ptr, table_width);

    if (total_rows == 0)
    {
        printf("No Records Available.\n\n");

        if (!close_file(ptr))
        {
            return 1;
        }

        return 0;
    }

    rewind(ptr);

    char heading[3][100] = {
        "Roll Number",
        "Name",
        "Marks"};

    int max_width[3];

    for (int i = 0; i < 3; i++)
    {
        max_width[i] = max(table_width[i], strlen(heading[i])) + 2;
    }

    printf("+");

    for (int i = 0; i < 3; i++)
    {

        for (int j = 0; j < max_width[i]; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n");

    printf("|");

    for (int i = 0; i < 3; i++)
    {
        int left_padding = (max_width[i] - strlen(heading[i])) / 2;

        int right_padding = max_width[i] - strlen(heading[i]) - left_padding;

        printf("%*s%s%*s|",
               left_padding, "",
               heading[i],
               right_padding, "");
    }

    printf("\n");

    printf("+");

    for (int i = 0; i < 3; i++)
    {

        for (int j = 0; j < max_width[i]; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n");

    int row_count = 0;

    while (row_count < total_rows)
    {
        if (fscanf(ptr, "%d |%49[^|]|%f",
                   &s.roll,
                   s.name,
                   &s.marks) != 3)
        {
            break;
        }

        printf("|");

        digit_count = 0;

        int student_roll_number = s.roll;

        while (student_roll_number > 0)
        {
            digit_count++;

            student_roll_number = student_roll_number / 10;
        }

        int left_padding = (max_width[0] - digit_count) / 2;

        int right_padding = max_width[0] - digit_count - left_padding;

        printf("%*s%d%*s|",
               left_padding, "",
               s.roll,
               right_padding, "");

        printf(" %-*s|",
               max_width[1] - 1,
               s.name);

        char float_length_buffer[100];

        int float_length;

        float_length = snprintf(float_length_buffer, sizeof(float_length_buffer), "%.2f", s.marks);

        if (s.marks == 0)
        {
            float_length = 1;
        }

        left_padding = (max_width[2] - float_length) / 2;

        right_padding = max_width[2] - float_length - left_padding;

        printf("%*s%.2f%*s|",
               left_padding, "",
               s.marks,
               right_padding, "");

        printf("\n");

        row_count++;
    }

    printf("+");

    for (int i = 0; i < 3; i++)
    {

        for (int j = 0; j < max_width[i]; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n\n");

    if (!close_file(ptr))
    {
        return 1;
    }

    return 0;
}

int search_student()
{
    FILE *ptr = NULL;

    struct Student s;

    int found = 0;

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

        if (!close_file(ptr))
        {
            return 1;
        }

        return 0;
    }

    rewind(ptr);

    int user_input;

    do
    {

        printf("Enter the Roll Number of the student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &user_input);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && user_input < 1)
        {
            printf("Roll number can't be Negative or equal to 0.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;

            continue;
        }
    }

    while (!is_an_integer);

    while (fscanf(ptr, "%d|%49[^|]|%f",
                  &s.roll,
                  s.name,
                  &s.marks) == 3)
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

    if (!close_file(ptr))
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

    int found = 0;

    do
    {

        printf("Enter the Number of Students : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &no_of_students);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && no_of_students < 2)
        {
            printf("A minimum of 2 students is required.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;

            continue;
        }

    } while (!is_an_integer);

    ptr = fopen("student_record.txt", "a+");

    if (ptr == NULL)
    {
        printf("Unable to create or open the file!!!\n\n");

        return 1;
    }

    for (i = 1; i <= no_of_students; i++)
    {

        do
        {
            rewind(ptr);

            printf("Enter the Roll Number of student %d : ", i);

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_an_integer = validate_integer(buffer_string, &temp_roll_no);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_an_integer && temp_roll_no < 1)
            {
                printf("Roll Number can't be negative.\n\n");

                printf("Please enter a valid input.\n\n");

                is_an_integer = false;

                continue;
            }

            while (fscanf(ptr, "%d|%49[^|]|%f",
                          &s.roll,
                          s.name,
                          &s.marks) == 3)
            {
                if (s.roll == temp_roll_no)
                {

                    printf("ERROR : Roll number already exist!!!\n\n");

                    is_an_integer = false;

                    break;
                }
            }
        } while (!is_an_integer);

        if (found == 0)
        {
            s.roll = temp_roll_no;

            do
            {

                char buffer_student_name[50];

                printf("Enter name of the student %d : ", i);

                fgets(buffer_student_name, 50, stdin);

                is_an_string = validate_name(buffer_student_name, s.name);

                if (!is_an_string)
                {
                    printf("ERROR : Invalid Input!!!\n\n");

                    printf("Please enter a valid input.\n\n");
                }

            } while (!is_an_string);

            do
            {
                printf("Enter marks of the student %d : ", i);

                fgets(buffer_string, BUFFER_SIZE, stdin);

                is_a_float = validate_marks(buffer_string, &s.marks);

                if (!is_a_float)
                {
                    printf("ERROR : Invalid Input!!!\n\n");

                    printf("Please enter a valid input.\n\n");

                    continue;
                }

                if (is_a_float && (s.marks > 100 || s.marks < 0))
                {
                    printf("Marks can't be Negative or Greater than 100.\n\n");

                    is_a_float = false;
                }

            } while (!is_a_float);

            if (fprintf(ptr, "%d|%s|%.2f\n",
                        s.roll,
                        s.name,
                        s.marks) < 0)
            {
                printf("File writing unsuccessful!!!\n\n");

                if (!close_file(ptr))
                {
                    return 1;
                }

                return 1;
            }
        }
    }

    if (!close_file(ptr))
    {
        return 1;
    }

    printf("Student Records Added Successfully.\n\n");

    return 0;
}

bool close_file(FILE *file)
{

    if (fclose(file) != 0)
    {
        printf("ERROR : Unable to close the file!!!\n\n");

        file = NULL;

        return false;
    }

    file = NULL;

    return true;
}

bool validate_integer(char *string, int *integer)
{

    int i = 0;

    int string_length;

    int buffer_index = 0;

    char integer_buffer[BUFFER_SIZE];

    while (isspace(string[i]))
    {
        i++;
    }

    string_length = strlen(string);

    if (string_length == i)
    {
        return false;
    }

    if (string[i] == '-')
    {
        integer_buffer[buffer_index] = '-';

        buffer_index++;

        i++;

        if (!isdigit(string[i]))
        {
            return false;
        }
    }

    while (i < string_length && !isspace(string[i]))
    {
        if (!isdigit(string[i]))
        {
            return false;
        }

        integer_buffer[buffer_index] = string[i];

        buffer_index++;

        i++;
    }

    integer_buffer[buffer_index] = '\0';

    while (isspace(string[i]))
    {
        i++;
    }

    if (string[i] != '\0')
    {
        return false;
    }

    *integer = atoi(integer_buffer);

    return true;
}

bool validate_name(char *string, char *final_string)
{

    int i = 0;

    int string_length;

    int buffer_index = 0;

    int end = strlen(string);

    char string_buffer[BUFFER_SIZE];

    while (isspace(string[i]))
    {
        i++;
    }

    while (end > i && isspace((unsigned char)string[end - 1]))
    {
        end--;
    }

    string_length = strlen(string);

    if (string_length == i)
    {
        return false;
    }

    while (i < end)
    {
        if ((string[i] < 'a' || string[i] > 'z') && (string[i] < 'A' || string[i] > 'Z'))
        {
            return false;
        }

        string_buffer[buffer_index] = string[i];

        buffer_index++;

        i++;
    }

    string_buffer[buffer_index] = '\0';

    strcpy(final_string, string_buffer);

    return true;
}

bool validate_marks(char *string, float *number)
{

    int i = 0;

    int string_length;

    int buffer_index = 0;

    int decimal_count = 0;

    char double_buffer[BUFFER_SIZE];

    while (isspace(string[i]))
    {
        i++;
    }

    string_length = strlen(string);

    if (string_length == i)
    {
        return false;
    }

    if (string[i] == '-')
    {
        double_buffer[buffer_index] = '-';

        buffer_index++;

        i++;

        if (!isdigit(string[i]) && string[i] != '.')
        {
            return false;
        }
    }

    if (string[i] == '.')
    {
        double_buffer[buffer_index] = '.';

        buffer_index++;

        i++;

        if (!isdigit(string[i]))
        {
            return false;
        }
    }

    while (i < string_length && !isspace(string[i]))
    {
        if (!isdigit(string[i]) && string[i] != '.')
        {
            return false;
        }

        if (string[i] == '.')
        {
            decimal_count++;
        }

        double_buffer[buffer_index] = string[i];

        buffer_index++;

        i++;
    }

    if (decimal_count > 1)
    {
        return false;
    }

    double_buffer[buffer_index] = '\0';

    while (isspace(string[i]))
    {
        i++;
    }

    if (string[i] != '\0')
    {
        return false;
    }

    *number = atof(double_buffer);

    return true;
}

int calculate_max_width(FILE *file, int max_width[3])
{

    struct Student s;

    int width_array[BUFFER_SIZE][3];

    int i = 0;

    while (fscanf(file, "%d| %49[^|]|%f",
                  &s.roll,
                  s.name,
                  &s.marks) == 3)
    {

        int digit_count = 0;

        int student_roll_number = s.roll;

        while (student_roll_number > 0)
        {
            digit_count++;

            student_roll_number = student_roll_number / 10;
        }

        width_array[i][0] = digit_count;

        width_array[i][1] = strlen(s.name);

        char float_length_buffer[100];

        int float_length;

        float_length = snprintf(float_length_buffer, sizeof(float_length_buffer), "%g", s.marks);

        width_array[i][2] = float_length;

        i++;
    }

    if (i == 0)
    {
        return 0;
    }

    for (int j = 0; j < 3; j++)
    {

        int largest_number = width_array[0][j];

        for (int k = 1; k < i; k++)
        {

            if (width_array[k][j] > largest_number)
            {
                largest_number = width_array[k][j];
            }
        }

        max_width[j] = largest_number;
    }

    return i;
}

int max(int x, int y)
{

    if (x > y)
    {
        return x;
    }
    else
    {
        return y;
    }
}

int change_Record()
{
    FILE *file1 = NULL;

    FILE *file2 = NULL;

    file1 = fopen("student_record.txt", "r");

    if (file1 == NULL)
    {
        printf("ERROR: Unable to Open the file!!!\n\n");

        return 1;
    }

    file2 = fopen("temporary_records.txt", "w");

    if (file2 == NULL)
    {
        printf("ERROR: Unable to Open the file!!!\n\n");

        return 1;
    }

    struct Student s;

    int user_input_roll;

    int found = 0;

    do
    {

        printf("Enter the Roll Number of the student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &user_input_roll);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && user_input_roll < 1)
        {
            printf("Roll Number can't be less than 1.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    while ((fscanf(file1, "%d| %49[^|]|%f",
                   &s.roll,
                   s.name,
                   &s.marks)) == 3)
    {
        if (s.roll == user_input_roll)
        {
            found = 1;

            break;
        }
    }

    if (found == 0)
    {
        printf("Record Does Not exist.\n\n");
        return 0;
    }

    rewind(file1);

        while ((fscanf(file1, "%d| %49[^|]|%f",
                   &s.roll,
                   s.name,
                   &s.marks)) == 3)
    {
        if (s.roll != user_input_roll)
        {
            fprintf(file2, "%d|%s|%.2f\n",
                    s.roll,
                    s.name,
                    s.marks);
        }
        else
        {
            break;
        }
    }

    int user_choice;

    do
    {

        printf("What do you want to change : \n\n");
        printf("1. Name\n");
        printf("2. Marks\n");
        printf("3. Both Name and Marks\n");
        printf("4. Nothing\n\n");
        printf("Enter your choice : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &user_choice);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && (user_choice < 1 || user_choice > 4))
        {
            printf("Roll Number can't be less than 1 or greater than 4.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    if (user_choice == 4)
    {
        printf("\n");

        return 0;
    }

    s.roll = user_input_roll;

    switch (user_choice)
    {
    case 1:

        do
        {

            char buffer_student_name[50];

            printf("Enter the modified name of the student : ");

            fgets(buffer_student_name, 50, stdin);

            is_an_string = validate_name(buffer_student_name, s.name);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }
        } while (!is_an_string);

        break;

    case 2:

        do
        {
            printf("Enter the modified marks of the student : ");

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_a_float = validate_marks(buffer_string, &s.marks);

            if (!is_a_float)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_a_float && (s.marks > 100 || s.marks < 0))
            {
                printf("Marks can't be Negative or Greater than 100.\n\n");

                is_a_float = false;
            }

        } while (!is_a_float);

        break;

    case 3:

        do
        {

            char buffer_student_name[50];

            printf("Enter the modified name of the student : ");

            fgets(buffer_student_name, 50, stdin);

            is_an_string = validate_name(buffer_student_name, s.name);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }
        } while (!is_an_string);

        do
        {
            printf("Enter the modified marks of the student : ");

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_a_float = validate_marks(buffer_string, &s.marks);

            if (!is_a_float)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_a_float && (s.marks > 100 || s.marks < 0))
            {
                printf("Marks can't be Negative or Greater than 100.\n\n");

                is_a_float = false;
            }

        } while (!is_a_float);

        break;

    default:
        break;
    }

    fprintf(file2, "%d|%s|%.2f\n",
            s.roll,
            s.name,
            s.marks);

    while (fscanf(file1, "%d| %49[^|]|%f\n",
                  &s.roll,
                  s.name,
                  &s.marks) == 3)
    {
        fprintf(file2, "%d|%s|%.2f\n",
                s.roll,
                s.name,
                s.marks);
    }

    if (!close_file(file1))
    {
        return 1;
    }

    if (!close_file(file2))
    {
        return 1;
    }

    remove("student_record.txt");

    rename("temporary_records.txt", "student_record.txt");

    printf("Student record updated Successfully.\n\n");

    return 0;
}

int delete_record()
{

    FILE *file1 = NULL;
    FILE *file2 = NULL;

    file1 = fopen("student_record.txt", "r");

    if (file1 == NULL)
    {
        printf("ERROR: Unable to Open the file!!!\n\n");

        return 1;
    }

    file2 = fopen("temporary_records.txt", "w");

    if (file2 == NULL)
    {
        printf("ERROR: Unable to Open the file!!!\n\n");

        return 1;
    }

    struct Student s;

    int temp_roll_no;

    do
    {

        printf("Enter the Roll Number of the student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temp_roll_no);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temp_roll_no < 1)
        {
            printf("Roll Number can't be less than 1.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    while ((fscanf(file1, "%d| %49[^|]|%f",
                   &s.roll,
                   s.name,
                   &s.marks)) == 3)
    {

        if (s.roll == temp_roll_no)
        {
            continue;
        }

        fprintf(file2, "%d|%s|%.2f\n", s.roll, s.name, s.marks);
    }

    if (!close_file(file1))
    {
        return 1;
    }

    if (!close_file(file2))
    {
        return 1;
    }

    remove("student_record.txt");

    rename("temporary_records.txt", "student_record.txt");

    printf("Student record updated Successfully.\n\n");

    return 0;
}