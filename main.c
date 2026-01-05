// crud for any domain

#include <stdio.h>
#include <string.h>
#define MAX_FIELDS 10
#define SIZE_OF_STRING 50
#define FILENAME "records.dat"

int status = 1;
int getFieldCount(void);
int load_fields_into_array(char fields[MAX_FIELDS][SIZE_OF_STRING]);
int createRecord();
int showAllRecords();
int updateRecord();
int deleteRecord();
void printMenu();

int main()
{
	int fieldCount = getFieldCount();
	printf("The field count is: %d\n", fieldCount);
	char fields[MAX_FIELDS][SIZE_OF_STRING];
	fieldCount = load_fields_into_array(fields);
	if(fieldCount == 0)
	{
		printf("No fields loaded.");
	}
	else
	{
		printf("\nLoaded files: \n");
		int counter = 0;
		for(counter = 0; counter<fieldCount; counter++)
		{
			printf("%s\n", fields[counter]);
		}	
	}
	int choice;
    while(1) 
    {
        printMenu();
        //printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();     // consume newline left by scanf

        switch(choice) 
        {
            case 1:
                createRecord(fields, fieldCount);
                break;
            case 2:
                showAllRecords();
                break;
            case 3:
                updateRecord();
                break;
            case 4:
                deleteRecord();
                break;
            case 5:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        
        }
    }
	return 0;

}


int getFieldCount()
{
	FILE *fp;
	fp = fopen("fields.cfg", "r");
	if (fp == NULL)
    {
        perror("File open failed");
        return 0;
    }
	char field[100];
	int fieldCount = 0;

	while(fgets(field, sizeof(field), fp) != NULL)
	{
		fieldCount++;
	}
	fclose(fp);
	return fieldCount;
}

int load_fields_into_array(char fields[MAX_FIELDS][SIZE_OF_STRING])
{
	FILE *fp;
    char line[SIZE_OF_STRING];
    int count = 0;

    fp = fopen("fields.cfg", "r");
    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp))
    {
        if (line[0] == '\n')
            continue;

        line[strcspn(line, "\n")] = '\0';
        strcpy(fields[count], line);
        count++;
    }
    fclose(fp);
    return count;
}

void removeNewline(char *string)
{
    char *lastCharacter = &string[strlen(string) - 1];
    if (*lastCharacter == '\n')
        *lastCharacter = '\0';
}

void printMenu()
{
	char printMenu[SIZE_OF_STRING];
	FILE *fpMenu;
	int menuCounter = 1;
	fpMenu = fopen("printMenu.cfg", "r");
	while(fgets(printMenu, SIZE_OF_STRING, fpMenu))
	{
		removeNewline(printMenu);
		printf("\n%s", printMenu);
		menuCounter++;
	}
	fclose(fpMenu);
}

int createRecord(char fields[MAX_FIELDS][SIZE_OF_STRING], int fieldCount)
{
    int counter;
    FILE *fp = fopen(FILENAME, "a");
    char input[SIZE_OF_STRING];

    for (counter = 0; counter < fieldCount; counter++)
    {
        
        if (strcmp(fields[counter], "status") == 0)
        {
            fprintf(fp, "ACTIVE");
        }
        else  
        {
            printf("Enter %s: ", fields[counter]);
            fgets(input, SIZE_OF_STRING, stdin);

            if (input[0] == '\n') 
            {
                counter--;
                continue;
            }

            input[strcspn(input, "\n")] = '\0';
            fprintf(fp, "%s", input);
        }

        if (counter < fieldCount - 1)
            fprintf(fp, ",");
        else
            fprintf(fp, "\n");
    }

    fclose(fp);
    printf("Record created successfully!\n");
    return 1;
}


// int createRecord(char fields[MAX_FIELDS][SIZE_OF_STRING], int fieldCount)
// {
//     FILE *fp = fopen(FILENAME, "a");

//     char input[SIZE_OF_STRING];
//     int counter;

//     for (counter = 0; counter < fieldCount; counter++)
//     {
//         printf("Enter %s: ", fields[counter]);

//         fgets(input, SIZE_OF_STRING, stdin);

//         if (input[0] == '\n')   
//         {
//             counter--;
//             continue;
//         }

//         input[strcspn(input, "\n")] = '\0';
//         fprintf(fp, "%s", input);
//     }
//     if (i < fieldCount - 1)
//     {
//             fprintf(fp, ",");
//     }
//     else{
//         fprintf(fp, "\n");
//     }
//     fclose(fp);
//     printf("Record created successfully!\n");
//     return 1;
// }


int showAllRecords()
{
	FILE *fp;
	char line[100];
	fp = fopen(FILENAME, "r");
	printf("\n\n--------All Records--------\n\n");
	while(fgets(line, sizeof(line), fp))
	{
		printf("%s", line);
	}
	fclose(fp);
	return 1;
}

int deleteRecord(){}

int updateRecord(){}