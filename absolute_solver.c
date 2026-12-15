#define MONOLOGUE 1                     // whether to talk
#define GO_THROUGH_WITH_IT 0            // whether to eat
#define SOLVE_SELF_IN_THE_END 1         // whether to solve itself
#define MAX_FILE_LENGTH_BYTES 100000000 // maximum file size to eat
#define OVERWRITE_MESSAGE "absolute_solver_was_here_:]_"

#include <stdio.h>
#include <dirent.h>
#include <string.h>

int n_elements_char_array(char arr[])
{
    int i = 0;
    while (arr[i] != '\0')
    {
        i++;
    }
    return i + 1;
}

void copy_char_array(char arr1[], char arr2[])
{
    int length = n_elements_char_array(arr1);

    for (int i = 0; i < length; i++)
    {
        arr2[i] = arr1[i];
    }
}

void sum_char_arrays(char arr1[], char arr2[], char arr_desitnation[])
{
    int length1 = n_elements_char_array(arr1) - 1; // -1 to remove the last \0
    int length2 = n_elements_char_array(arr2) - 1;

    for (int i = 0; i < length1; i++)
    {
        arr_desitnation[i] = arr1[i];
    }

    for (int i = 0; i < length2; i++)
    {
        arr_desitnation[i + length1] = arr2[i];
    }

    arr_desitnation[length1 + length2] = '\0';
}

int n_elements_sum_char_arrays(char arr1[], char arr2[])
{
    int length1 = n_elements_char_array(arr1) - 1; // -1 to remove \0
    int length2 = n_elements_char_array(arr2);     // no need to remove \0 here

    return length1 + length2;
}

void print_char_array_sum(char arr1[], char arr2[])
{
    int length_sum = n_elements_sum_char_arrays(arr1, arr2); // calculating how long the new array will be
    char arr_sum[length_sum];                                // marking the memory for that new array
    sum_char_arrays(arr1, arr2, arr_sum);                    // writing on that new array

    printf("%s\n", arr_sum); // printing the new array
}

void solve_file(char name[])
{
    FILE *fp = fopen(name, "r+b");

    // finding the length
    int length;

    for (length = 0; length < MAX_FILE_LENGTH_BYTES; length++)
    {
        fgetc(fp);

        if (feof(fp))
        {
            break;
        }
    }

    // if it's too long
    if (length == MAX_FILE_LENGTH_BYTES)
    {
        printf("WARNING: file is longer than the maximum read size\n");
        printf("WARNING: I will only overwrite the first %d bytes\n", MAX_FILE_LENGTH_BYTES);
    }

    // back to start
    rewind(fp);

    // overwriting
    char message[] = OVERWRITE_MESSAGE;
    int message_length = sizeof(message) - 1;
    int message_index;

    int i;
    for (i = 0; i < length; i++)
    {
        message_index = i % message_length;
        fputc(message[message_index], fp);
    }

    fclose(fp);
}

void sum_directories(char base[], char subdirectory[], char arr_desitnation[])
{
    int length1 = n_elements_char_array(base) - 1; // -1 to remove the last \0
    int length2 = n_elements_char_array(subdirectory) - 1;

    for (int i = 0; i < length1; i++)
    {
        arr_desitnation[i] = base[i];
    }

    arr_desitnation[length1] = '/';

    for (int i = 0; i < length2; i++)
    {
        arr_desitnation[length1 + 1 + i] = subdirectory[i];
    }

    arr_desitnation[length1 + 1 + length2] = '\0';
}

int n_elements_sum_directories(char base[], char subdirectory[])
{
    int length1 = n_elements_char_array(base) - 1;     // -1 to remove \0
    int length2 = n_elements_char_array(subdirectory); // no need to remove \0 here

    return length1 + 1 + length2; // +1 to add the / between base and subdirectory
}

void print_directory_sum(char base[], char subdirectory[])
{
    int length_sum = n_elements_sum_directories(base, subdirectory);
    char directory_sum[length_sum];

    sum_directories(base, subdirectory, directory_sum);

    printf("%s\n", directory_sum);
}

void print_directory(char base[])
{
    struct dirent *de;       // Pointer for directory entry
    DIR *dr = opendir(base); // directory entry

    while ((de = readdir(dr)) != NULL)
    {
        print_directory_sum(base, (*de).d_name);
    }
}

void recursively_print_files_to_solve(char base[])
{
    struct dirent *de;       // Pointer for directory entry
    DIR *dr = opendir(base); // directory entry

    if (dr == NULL) // no going forwards
    {
        printf("%s should be solved :]\n", base);
        return;
    }

    while ((de = readdir(dr)) != NULL) // diving into the folder
    {

        char length_subdirectory = n_elements_char_array((*de).d_name);
        char subdirectory[length_subdirectory];
        copy_char_array((*de).d_name, subdirectory);

        if (strcmp(subdirectory, ".")) // going back to the same is pointless
        {
            if (strcmp(subdirectory, "..")) // going backwards is really bad idea
            {
                if (strcmp(subdirectory, "absolute_solver")) // no deleting self yet
                {
                    int length_sum = n_elements_sum_directories(base, subdirectory);
                    char directory_sum[length_sum];

                    sum_directories(base, subdirectory, directory_sum);

                    recursively_print_files_to_solve(directory_sum);
                }
            }
        }
    }
    return;
}

void recursively_solve_directory(char base[])
{
    struct dirent *de;       // Pointer for directory entry
    DIR *dr = opendir(base); // directory entry

    if (dr == NULL) // no going forwards
    {
        solve_file(base);
        printf("%s was solved :]\n", base);
        return;
    }

    while ((de = readdir(dr)) != NULL) // diving into the folder
    {

        char length_subdirectory = n_elements_char_array((*de).d_name);
        char subdirectory[length_subdirectory];
        copy_char_array((*de).d_name, subdirectory);

        if (strcmp(subdirectory, ".")) // going back to the same is pointless
        {
            if (strcmp(subdirectory, "..")) // going backwards is really bad idea
            {
                if (strcmp(subdirectory, "absolute_solver")) // no deleting self yet
                {
                    int length_sum = n_elements_sum_directories(base, subdirectory);
                    char directory_sum[length_sum];

                    sum_directories(base, subdirectory, directory_sum);

                    recursively_solve_directory(directory_sum);
                }
            }
        }
    }
    return;
}

int main()
{
    printf("Greetings :] I am the absolute solver :]\n");

    char base[] = ".";

    if (MONOLOGUE)
    {
        printf("Here are files I want to eat :]\n");
        recursively_print_files_to_solve(base);
    }

    if (GO_THROUGH_WITH_IT)
    {
        printf("Let's eat :]\n");
        recursively_solve_directory(base);
    }

    if (SOLVE_SELF_IN_THE_END)
    {
        printf("Time to solve myself :]\n");
        solve_file("absolute_solver");
    }

    return 0;
}