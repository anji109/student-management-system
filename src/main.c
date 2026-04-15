#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct student{
	int id;
	char name[50];
	float marks;
};

int addStudent()
{
	struct student s;
	//system("rm -rf ../data/record.txt");
	FILE *fp = fopen("../data/record.txt","a");

	printf("Enter id:");
	scanf("%d", &s.id);
	printf("Enter Name:");
	scanf("%s", s.name);
	printf("Enter Marks:");
	scanf("%f", &s.marks);

	//	fprintf(fp,"ID:%d | Name:%s | Marks:%g\n",s.id, s.name, s.marks);
	fprintf(fp,"%d %s %g\n",s.id, s.name, s.marks);
	fclose(fp);
	printf("\n--Student Added Successfully--\n");

}

int viewStudent()
{
	FILE *fp = fopen("../data/record.txt","a+");
	struct student s;
	char buffer[500];
	printf("---------------------------\n");
	printf("-----Record Starts Here----\n");
	printf("---------------------------\n");
	/*	if (fp != NULL){
		fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks);
		printf("ID: %d | Name: %s | Marks: %0.2f\n", s.id, s.name, s.marks);
		}*/
	if (fp != NULL) {
		while (fgets(buffer, sizeof(buffer), fp)) {
			printf("%s", buffer);
		}
		printf("----------------------------\n");
		printf("------Record Ends Here------\n");
		printf("----------------------------\n");
		fclose(fp);
	}
}

int removeStudent()
{
	FILE *fp = fopen("../data/record.txt","r");
	FILE *fptemp = fopen("../data/temp.txt","a");
	struct student s;
	int found = 0;
	int deleteId;
	if (!fp && !fptemp){
		printf("files not find");
	}
	printf("Enter Student ID to delete: ");
	scanf("%d", &deleteId);

	//keep reading student record until end of file is reached
	while (fscanf(fp, "%d %s %g", &s.id, s.name, &s.marks) != EOF) {
		if (s.id != deleteId) {
			fprintf(fptemp, "%d %s %g\n", s.id, s.name, s.marks);
		} else {
			found = 1;
		}
	}
	fclose(fp);
	fclose(fptemp);

	if (found) {
		remove("../data/record.txt");       // Delete original file
		rename("../data/temp.txt", "../data/record.txt"); // Rename temp to original
		printf("Record with ID %d deleted successfully.\n", deleteId);
	} else {
		remove("../data/temp.txt"); // Clean up temp if no record was found
		printf("Record with ID %d not found.\n", deleteId);
	}
}

int searchStudent()
{
	FILE *fp = fopen("../data/record.txt","r");
	struct student s;
	int found = 0;
	int searchId;
	if (!fp){
		printf("file not find");
	}
	printf("Enter Student ID to search: ");
	scanf("%d", &searchId);
	while (fscanf(fp, "%d %s %g", &s.id, s.name, &s.marks) != EOF) {
		if (s.id == searchId) {
			printf("Record Found! ID: %d, Name:%s, Marks:%g", s.id, s.name, s.marks);
			found = 1;
		}
	}
	if(!found)
		printf("Record with ID %d not found.\n", searchId );
	fclose(fp);
}

void main()
{
	int choice;

	while(1)
	{
		printf("\n1.Add Student\n");
		printf("2.View Student\n");
		printf("3.Remove Student\n");
		printf("4.Search Student\n");
		printf("5.Exit\n");
		printf("Enter Choice:");
		scanf("%d", &choice);

		switch(choice)
		{
			case 1: addStudent();
				break;
			case 2: viewStudent();
				break;
			case 3: removeStudent();
				break;
			case 4: searchStudent();
				break;
			case 5: exit(0);
				break;
			default: printf("Invalid Choice");

		}
	}
}
