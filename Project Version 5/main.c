#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define VAT 0.05
#define FINE 25.0
#define MAX 100

int id[MAX], days[MAX], status[MAX], cat[MAX], synced[MAX];
int count = 0;

char name[MAX][31], place[MAX][100];
double value[MAX];

char *cat_name[] = {"", "Electronics", "Documents", "Other"};

void save(void);

void clear_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

void lower(char *s)
{
    int i;

    for (i = 0; s[i] != '\0'; i++)
    {
        s[i] = tolower((unsigned char)s[i]);
    }
}

int get_int(void)
{
    int n;

    if (scanf("%d", &n) != 1)
    {
        clear_line();
        return -1;
    }

    clear_line();
    return n;
}

double get_double(void)
{
    double n;

    if (scanf("%lf", &n) != 1)
    {
        clear_line();
        return -1;
    }

    clear_line();
    return n;
}

int get_id(void)
{
    int n;

    printf("Item ID> ");
    n = get_int();

    while (n <= 0)
    {
        printf("ID must be positivegive again!> ");
        n = get_int();
    }

    return n;
}

void read_record(int i)
{
    printf("Item name>  ");
    scanf("%30s", name[i]);
    clear_line();
    lower(name[i]);

    printf("Category (1.Electronics 2.Documents 3.Other)> ");
    cat[i] = get_int();

    while (cat[i] < 1 || cat[i] > 3)
    {
        printf("Pick 1 to 3!!> ");
        cat[i] = get_int();
    }

    printf("Location> ");
    scanf("%99s", place[i]);
    clear_line();

    if (status[i] == 1)
    {
        printf("Estimated value> ");
        value[i] = get_double();

        while (value[i] < 0)
        {
            printf("Can't be negative> ");
            value[i] = get_double();
        }

        days[i] = 0;
    }
    else
    {
        value[i] = 0;

        printf("Days in storage> ");
        days[i] = get_int();

        while (days[i] < 0)
        {
            printf("Cannot be negative> ");
            days[i] = get_int();
        }
    }

    synced[i] = 0;
}

double total_cost(int i)
{
    return days[i] * FINE + value[i] * VAT;
}

void print_record(int i)
{
    // int j, k;

    printf("\nStatus: %s\n", status[i] == 1 ? "LOST" : "FOUND");
    printf("Name: %s\n", name[i]);
    printf("Category: %s\n", cat_name[cat[i]]);
    printf("Location: %s\n", place[i]);
    printf("Sync: %s\n", synced[i] == 1 ? "Synchronized" : "Unsynchronized");

    for (int j = 1; j <= 2; j++)
    {
        for (int k = 1; k <= 9; k++)
        {
            printf("-----------");
        }

        printf("\n");
    }

    printf("%-6s %-6s %-9s %-9s %-9s %-9s\n",
           "ID", "Days", "Value", "Fine", "VAT", "Total");

    printf("%-6d %-6d %-9.2f %-9.2f %-9.2f %-9.2f\n",
           id[i], days[i], value[i],
           days[i] * FINE, value[i] * VAT, total_cost(i));

    for (int j = 1; j <= 2; j++)
    {
        for (int k = 1; k <= 9; k++)
        {
            printf("-----------");
        }

        printf("\n");
    }
}

int search_id(int key)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (id[i] == key)
            return i;
    }

    return -1;
}

int find_record(void)
{
    int pos = search_id(get_id());

    if (pos == -1)
        printf("Item not found.\n");

    return pos;
}

void add_record(int type)
{
    int key;

    if (count == MAX)
    {
        printf("Registryy is FULL!!\n");
        return;
    }

    key = get_id();

    if (search_id(key) != -1)
    {
        printf("This ID is already been used.\n");
        return;
    }

    id[count] = key;
    status[count] = type;

    read_record(count);

    count++;
    save();
    print_record(count - 1);
}

void show_summary(void)
{
    int table[4][3] = {{0}};
    double sum = 0;
    int i;

    for (i = 0; i < count; i++)
    {
        sum += total_cost(i);
        table[cat[i]][status[i]]++;
    }

    printf("\nRecords: %d\nGrand total: %.2f\n\n", count, sum);
    printf("CATEGORY\tLOST\tFOUND\n");

    for (i = 1; i <= 3; i++)
    {
        printf("%-12s\t%d\t%d\n", cat_name[i], table[i][1], table[i][2]);
    }
}

int find_part(char s1[], char s2[])
{
    int i, len;
    char temp[31];

    len = strlen(s2);

    for (i = 0; i <= strlen(s1) - len; i++)
    {
        strncpy(temp, s1 + i, len);
        temp[len] = '\0';

        if (strcmp(temp, s2) == 0)
            return i;
    }

    return -1;
}

void search_name(void)
{
    char part[31];
    int i, found = 0;

    printf("Part of the name> ");
    scanf("%30s", part);
    clear_line();

    lower(part);

    for (i = 0; i < count; i++)
    {
        if (find_part(name[i], part) != -1)
        {
            print_record(i);
            found++;
        }
    }

    if (!found)
        printf("Item not FOUND dearr.\n");
}
void update_record(void)
{
    int n = find_record();

    if (n == -1)
        return;

    printf("Status (1=Lost, 2=Found)> ");
    status[n] = get_int();

    while (status[n] != 1 && status[n] != 2)
    {
        printf("Enter 1 or 2!! > ");
        status[n] = get_int();
    }

    read_record(n);
    save();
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
        status[i] = status[i + 1];
        cat[i] = cat[i + 1];
        days[i] = days[i + 1];
        value[i] = value[i + 1];
        synced[i] = synced[i + 1];

        strcpy(name[i], name[i + 1]);
        strcpy(place[i], place[i + 1]);
    }

    count--;
    save();

    printf("Item deleted.\n");
}

void save(void)
{
    FILE *fp = fopen("lost_found.txt", "w");
    int i;

    if (fp == NULL)
    {
        printf("Cannot save the file.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (fprintf(fp, "%d %s %d %d %s %d %.2f %d\n",
                    id[i], name[i], status[i], cat[i],
                    place[i], days[i], value[i], 1) < 0)
        {
            printf("Cannot save the file.\n");
            fclose(fp);
            return;
        }

        synced[i] = 1;
    }

    fclose(fp);
}

void load(void)
{
    FILE *fp = fopen("lost_found.txt", "r");

    if (fp == NULL)
        return;

    while (count < MAX)
    {
        if (fscanf(fp, "%d %30s %d %d %99s %d %lf %d",
                   &id[count], name[count], &status[count],
                   &cat[count], place[count], &days[count],
                   &value[count], &synced[count]) != 8)
            break;

        lower(name[count]);
        count++;
    }

    fclose(fp);
}

int main(void)
{
    int choice, i, n;

    printf("\n << LOST AND FOUND REGISTRY >>\n");

    load();

    do
    {
        printf("\n1. Report Lost\n2. Report Found\n3. Summary\n4. Exit\n");
        printf("5. Search by ID\n6. Search by Name\n7. Update\n8. Delete\n");
        printf("9. List All\n\nChoice> ");

        choice = get_int();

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
            save();
            printf("Thank You!!!\n");
            break;

        case 5:
            if ((n = find_record()) != -1)
                print_record(n);
            break;

        case 6:
            search_name();
            break;

        case 7:
            update_record();
            break;

        case 8:
            delete_record();
            break;

        case 9:
            for (i = 0; i < count; i++)
            {
                print_record(i);
            }
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
