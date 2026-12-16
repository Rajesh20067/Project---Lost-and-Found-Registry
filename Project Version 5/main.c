//PROJECT VERSION 5

#include <stdio.h>
#include <string.h>

#define VAT 0.05
#define DAILY_FINE 25.0
#define MAX 100

int id[MAX], days[MAX], status[MAX], category[MAX], count = 0;

char name[MAX][31];
double value[MAX], fine, vat, grand_total = 0;

char category_name[4][12] = {"", "Electronics", "Documents", "Other"};

void banner(void)
{
    printf(" << LOST AND FOUND REGISTRY >>\n");
}

/* reads a number and clears the rest of the line, gives -1 for wrong input */
int read_number(void)
{
    int number = -1;

    scanf("%d", &number);
    while (getchar() != '\n');
   { return number; }
}

double read_value(void)
{
    double number = -1;

    scanf("%lf", &number);
    while (getchar() != '\n');
    return number;
}

int read_id(void)
{
    int key;

    printf("Enter Item ID>  ");
    key = read_number();

    while (key <= 0)
    {
        printf("ID must be positive. Enter again> ");
        key = read_number();
    }
    return key;
}

void read_record(int i)
{
    printf("Enter Item Name (no space)> ");
    scanf("%30s", name[i]);
    while (getchar() != '\n');

    printf("Enter Category (1.Electronics 2.Documents 3.Other)> ");
    category[i] = read_number();

    while (category[i] < 1 || category[i] > 3)
    {
        printf("Category must be 1 to 3. Enter again> ");
        category[i] = read_number();
    }

    printf("Enter Item Value> ");
    value[i] = read_value();

    while (value[i] < 0)
    {
        printf(" The Value cannot be negative. Please enter again> ");
        value[i] = read_value();
    }

    printf("Enter Days in Storage> ");
    days[i] = read_number();

    while (days[i] < 0)
    {
        printf("Days cannot be negative. Enter again> ");
        days[i] = read_number();
    }
}

double calculate_total(int d, double v)
{
    fine = d * DAILY_FINE;
    vat = v * VAT;
    return (fine + vat);
}

void print_record(int n)
{
    int i, j;
    double total = calculate_total(days[n], value[n]);

    if (status[n] == 1)
        printf("\nStatus: LOST ITEM!!\n");
    else if (status[n] == 2)
        printf("\nStatus: FOUND ITEM!!!\n");

    printf("Name: %s    Category: %s\n\n", name[n], category_name[category[n]]);

    for (i = 1; i <= 2; i++)
    {
        for (j = 1; j <= 9; j++)
            printf("----------");
        printf("\n");
    }

    for (i = 1; i <= 6; i++)
    {
        if (i == 1)
            printf("ID\t\t");
        else if (i == 2)
            printf("DAYS\t\t");
        else if (i == 3)
            printf("VALUE\t\t");
        else if (i == 4)
            printf("FINE\t\t");
        else if (i == 5)
            printf("VAT\t\t");
        else if (i == 6)
            printf("TOTAL\n");
    }

    printf("%d\t\t%d\t\t%.2lf\t\t%.2lf\t\t%.2lf\t\t%.2lf\n",
           id[n], days[n], value[n], fine, vat, total);

    for (i = 1; i <= 2; i++)
    {
        for (j = 1; j <= 9; j++)
           { printf("----------"); }
        printf("\n\n");
    }
}

/* two answers come back through pointers */
void search_by_id(int key, int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;

    for (i = 0; i < count; i++)
    {
        if (id[i] == key)
        {
            *pos = i;
            *found = 1;
        }
    }
}

int find_record(void)
{
    int pos, found;

    search_by_id(read_id(), &pos, &found);
    if (!found)
        printf("Item not found.\n");

    return pos;
}

void add_record(int choice)
{
    int key, pos, found;

    if (count == MAX)
    {
        printf("Registry is full.\n");
        return;
    }

    key = read_id();
    search_by_id(key, &pos, &found);

    if (found)
    {
        printf("This ID is already used.\n");
        return;
    }

    id[count] = key;
    status[count] = choice;
    read_record(count);
    print_record(count);
    count++;
}

/* summary with a 2-D array: category (row) by lost/found (column) */
void show_summary(void)
{
    int table[4][3] = {{0}};
    int i;

    grand_total = 0;
    for (i = 0; i < count; i++)
    {
        grand_total += calculate_total(days[i], value[i]);
        table[category[i]][status[i]]++;
    }

    printf("Total Records: %d\n", count);
    printf("Grand Total: %.2lf\n\n", grand_total);

    printf("CATEGORY\tLOST\tFOUND\n");
    for (i = 1; i <= 3; i++)
        printf("%-12s\t%d\t%d\n", category_name[i], table[i][1], table[i][2]);
}

void search_by_name(void)
{
    char part[31];
    int i, j, matches = 0;

    printf("Enter part of name> ");
    scanf("%30s", part);
    while (getchar() != '\n');

    for (i = 0; i < count; i++)
    {
        for (j = 0; name[i][j] != '\0'; j++)
        {
            if (strncmp(&name[i][j], part, strlen(part)) == 0)
            {
                print_record(i);
                matches++;
                break;
            }
        }
    }

    if (matches == 0)
        printf("Item not found.\n");
}

void update_record(void)
{
    int n = find_record();

    if (n == -1)
        return;

    printf("Enter Status (1=Lost, 2=Found)> ");
    status[n] = read_number();

    while (status[n] != 1 && status[n] != 2)
    {
        printf("Enter 1 or 2> ");
        status[n] = read_number();
    }

    read_record(n);
    print_record(n);
}

void delete_record(void)
{
    int i, n = find_record();

    if (n == -1)
        return;

    for (i = n; i < count - 1; i++)
    {
        id[i] = id[i + 1];
        strcpy(name[i], name[i + 1]);
        status[i] = status[i + 1];
        category[i] = category[i + 1];
        days[i] = days[i + 1];
        value[i] = value[i + 1];
    }
    count--;
    printf("Item deleted.\n");
}

void save_to_file(void)
{
    FILE *fp = fopen("lost_found.txt", "w");
    int i;

    if (fp == NULL)
    {
        printf("Cannot save the file.\n");
        return;
    }

    for (i = 0; i < count; i++)
        fprintf(fp, "%d %s %d %d %d %.2lf\n",
                id[i], name[i], status[i], category[i], days[i], value[i]);
    fclose(fp);
}

void load_from_file(void)
{
    FILE *fp = fopen("lost_found.txt", "r");

    if (fp == NULL)
        return;

    while (count < MAX &&
           fscanf(fp, "%d %30s %d %d %d %lf", &id[count], name[count],
                  &status[count], &category[count], &days[count], &value[count]) == 6)
        count++;
    fclose(fp);
}

int main(void)
{
    int choice, i, n;

    banner();
    load_from_file();

    do
    {
        printf("\n1. Report Lost\n2. Report Found\n");
        printf("3. Show Summary\n4. Exit\n");
        printf("5. Search by ID\n6. Search by Name\n");
        printf("7. Update\n8. Delete\n9. List All\n\nChoice> ");
        choice = read_number();

        switch (choice)
        {
        case 1:
        case 2:
            add_record(choice);
            break;

        case 3:
            show_summary();
            break;

        case 4:
            save_to_file();
            printf("Thank You!!!\n");
            break;

        case 5:
            n = find_record();
            if (n != -1)
                print_record(n);
            break;

        case 6:
            search_by_name();
            break;

        case 7:
            update_record();
            break;

        case 8:
            delete_record();
            break;

        case 9:
            for (i = 0; i < count; i++)
                print_record(i);
            break;

        default:
            printf("Invalid Choice!\n");
        }
    }
    while (choice != 4);

    return 0;
}
