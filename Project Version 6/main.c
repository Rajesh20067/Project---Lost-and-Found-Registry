#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define VAT 0.05
#define FINE 25.0
#define MAX 100

struct Date
{
    int day, month, year;
};

struct Record
{
    int id, status, cat, days, synced;
    char name[31], place[100];
    double value;
    struct Date date;
    struct Date collect_date;
};

struct Record item[MAX];
int count = 0;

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
        printf("ID must be positive!!!> ");
        n = get_int();
    }

    return n;
}

int leap_year(int year)
{
    if (year % 400 == 0)
        return 1;

    if (year % 100 == 0)
        return 0;

    if (year % 4 == 0)
        return 1;

    return 0;
}

int days_in_month(int month, int year)
{
    int month_days[] =
        {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && leap_year(year))
        return 29;

    return month_days[month];
}

struct Date get_date(void)
{
    struct Date d;

    printf("Year> ");
    d.year = get_int();

    while (d.year < 2000 || d.year > 2100)
    {
        printf("Year must be 2000 to 2100!!> ");
        d.year = get_int();
    }

    printf("Month> ");
    d.month = get_int();

    while (d.month < 1 || d.month > 12)
    {
        printf("Month must be 1 to 12!!> ");
        d.month = get_int();
    }

    printf("Day> ");
    d.day = get_int();

    while (d.day < 1 || d.day > days_in_month(d.month, d.year))
    {
        printf("Day must be 1 to %d!!> ", days_in_month(d.month, d.year));
        d.day = get_int();
    }

    return d;
}

int date_to_days(struct Date d)
{
    int year = d.year - 1;
    int total, i;
    int month_days[] =
        {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    total = 365 * year + year / 4 - year / 100 + year / 400;

    for (i = 1; i < d.month; i++)
    {
        total += month_days[i];
    }

    if (d.month > 2 && leap_year(d.year))
        total++;

    total += d.day;

    return total;
}

struct Record read_record(int id, int type)
{
    struct Record r;

    r.id = id;
    r.status = type;

    printf("Item name>  ");
    scanf("%30s", r.name);
    clear_line();
    lower(r.name);

    printf("Category (1.Electronics 2.Documents 3.Other)> ");
    r.cat = get_int();

    while (r.cat < 1 || r.cat > 3)
    {
        printf("Pick 1 to 3!!> ");
        r.cat = get_int();
    }

    printf("Location> ");
    scanf("%99s", r.place);
    clear_line();

    printf("Date reported\n");
    r.date = get_date();

    r.collect_date.day = 0;
    r.collect_date.month = 0;
    r.collect_date.year = 0;
    r.days = 0;

    if (r.status == 1)
    {
        printf("Estimated value> ");
        r.value = get_double();

        while (r.value < 0)
        {
            printf("Can't be negative> ");
            r.value = get_double();
        }
    }
    else
    {
        r.value = 0;
    }

    r.synced = 0;
    return r;
}

double total_cost(struct Record r)
{
    if (r.status == 1)
        return r.value * VAT;

    if (r.status == 3)
        return r.days * FINE;

    return 0;
}

void print_record(struct Record r)
{
    printf("\nStatus: %s\n",
           r.status == 1 ? "LOST" :
           r.status == 2 ? "FOUND" : "COLLECTED");
    printf("Name: %s\n", r.name);
    printf("Category: %s\n", cat_name[r.cat]);
    printf("Location: %s\n", r.place);
    printf("Date: %02d/%02d/%04d\n", r.date.day, r.date.month, r.date.year);

    if (r.status == 3)
    {
        printf("Collection Date: %02d/%02d/%04d\n",
               r.collect_date.day, r.collect_date.month, r.collect_date.year);
    }

    printf("Sync: %s\n", r.synced == 1 ? "Synchronized" : "Unsynchronized");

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
           r.id, r.days, r.value,
           r.days * FINE, r.value * VAT, total_cost(r));

    for (int j = 1; j <= 2; j++)
    {
        for (int k = 1; k <= 9; k++)
        {
            printf("-----------");
        }

        printf("\n");
    }
}


int search_id(struct Record a[], int low, int high, int key)
{
    int mid;

    if (low > high)
        return -1;

    mid = (low + high) / 2;

    if (a[mid].id == key)
        return mid;

    if (key < a[mid].id)
        return search_id(a, low, mid - 1, key);

    return search_id(a, mid + 1, high, key);
}

int find_record(void)
{
    int pos = search_id(item, 0, count - 1, get_id());

    if (pos == -1)
        printf("Item not found.\n");

    return pos;
}

void add_record(int type)
{
    int key, pos;
    struct Record r;

    if (count == MAX)
    {
        printf("Registryy is FULL!!\n");
        return;
    }

    key = get_id();

    if (search_id(item, 0, count - 1, key) != -1)
    {
        printf("This ID is already been used.\n");
        return;
    }

    r = read_record(key, type);


    pos = count;

    while (pos > 0 && item[pos - 1].id > key)
    {
        item[pos] = item[pos - 1];
        pos--;
    }

    item[pos] = r;
    count++;
    save();
    print_record(item[pos]);
}

void show_summary(void)
{
    int table[4][4] = {{0}};
    double sum = 0;
    int i;

    for (i = 0; i < count; i++)
    {
        sum += total_cost(item[i]);
        table[item[i].cat][item[i].status]++;
    }

    printf("\nRecords: %d\nGrand total: %.2f\n\n", count, sum);
    printf("CATEGORY\tLOST\tFOUND\tCOLLECTED\n");

    for (i = 1; i <= 3; i++)
    {
        printf("%-12s\t%d\t%d\t%d\n",
               cat_name[i], table[i][1], table[i][2], table[i][3]);
    }
}

int find_part(char s1[], char s2[])
{
    int i, len1, len2;
    char temp[31];

    len1 = strlen(s1);
    len2 = strlen(s2);

    for (i = 0; i <= len1 - len2; i++)
    {
        strncpy(temp, s1 + i, len2);
        temp[len2] = '\0';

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
        if (find_part(item[i].name, part) != -1)
        {
            print_record(item[i]);
            found++;
        }
    }

    if (!found)
        printf("Item not FOUND dearr.\n");
}

void collect_item(void)
{
    int pos, start, end;
    struct Date d;

    pos = search_id(item, 0, count - 1, get_id());

    if (pos == -1)
    {
        printf("Item not found.\n");
        return;
    }

    if (item[pos].status != 2)
    {
        printf("This item is not available for collection.\n");
        return;
    }

    printf("Collection Date\n");
    d = get_date();

    start = date_to_days(item[pos].date);
    end = date_to_days(d);

    if (end < start)
    {
        printf("Invalid collection date.\n");
        return;
    }

    item[pos].collect_date = d;
    item[pos].days = end - start;
    item[pos].status = 3;

    save();

    printf("\nItem collected successfully!\n");
    print_record(item[pos]);
}

void update_record(void)
{
    int type, n = find_record();

    if (n == -1)
        return;

    if (item[n].status == 3)
    {
        printf("Collected item cannot be updated.\n");
        return;
    }

    printf("Status (1=Lost, 2=Found)> ");
    type = get_int();

    while (type != 1 && type != 2)
    {
        printf("Enter 1 or 2!! > ");
        type = get_int();
    }

    item[n] = read_record(item[n].id, type);
    save();
    print_record(item[n]);
}

void delete_record(void)
{
    int i, n = find_record();

    if (n == -1)
        return;

    for (i = n; i < count - 1; i++)
    {
        item[i] = item[i + 1];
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
item[i].synced = 1;

fprintf(fp, "%d %d %d %d %d %s %s %f %d %d %d %d %d %d\n",
item[i].id,
item[i].status,
item[i].cat,
item[i].days,
item[i].synced,
item[i].name,
item[i].place,
item[i].value,
item[i].date.day,
item[i].date.month,
item[i].date.year,
item[i].collect_date.day,
item[i].collect_date.month,
item[i].collect_date.year);
}

fclose(fp);
}



void load(void)
{
FILE *fp = fopen("lost_found.txt", "r");

if (fp == NULL)
return;

while (count < MAX &&
fscanf(fp, "%d %d %d %d %d %30s %99s %lf %d %d %d %d %d %d",
&item[count].id,
&item[count].status,
&item[count].cat,
&item[count].days,
&item[count].synced,
item[count].name,
item[count].place,
&item[count].value,
&item[count].date.day,
&item[count].date.month,
&item[count].date.year,
&item[count].collect_date.day,
&item[count].collect_date.month,
&item[count].collect_date.year) == 14)
{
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
        printf("9. List All\n10. Collect Found Item\n\nChoice> ");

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
                print_record(item[n]);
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
                print_record(item[i]);
            }
            break;

        case 10:
            collect_item();
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
