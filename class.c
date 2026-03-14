#include "class.h"

char kname[2][10] = {"A+~F", "P/F"}; // String for grading

int loadData(struct st_class* c[]){
	int count=0;
	FILE* file;

	file=fopen("classes.txt", "r");
	while(!feof(file)){
		c[count] = (struct st_class*)malloc(sizeof(struct st_class));
		int r = fscanf(file, "%d %s %d %d", &(c[count]->code),c[count]->name, &(c[count]->unit), &(c[count]->grading));
		if(r < 4) break;
		count++;
	}
	fclose(file);
	return count;
}

void printAllClasses(struct st_class* c[], int csize){
	for(int i=0; i<csize; i++){
		printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
	}
}

void saveAllClasses(struct st_class* c[], int csize){
	FILE* file;
	file = fopen("classes.txt", "w");
	for(int i=0; i<csize; i++){
		fprintf(file, "%d %s %d %d\n",c[i]->code, c[i]->name, c[i]->unit, c[i]->grading);
	}
	fclose(file);	
}

void findClasses(char* name, struct st_class* c[], int csize){
	int count = 0;

	printf("Searching (keyword : %s)\n", name);
	for(int i=0; i<csize; i++){
		if(strstr(c[i]->name, name)){
			printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
			count++;
		}
	}
	printf("%d classes found.\n", count);
}

// You must complete these functions.
int addNewClass(struct st_class* c[], int csize){
// Caution : Don't allow the duplicate class code.
// You must complete this function.

	struct st_class* p = (struct st_class*)malloc(sizeof(struct st_class));
	
	int duplicated;
	
	while(1){
		printf(">> code number > ");
		scanf("%d", &(p->code));

		duplicated = 0;
		for(int i = 0; i < csize; i++){
			if(c[i]->code == p->code){
				duplicated = 1;
				break;
			}
		}

		if(duplicated == 1){
			printf(">> Code duplicated! Retry.\n");
		}
		else{
			break;
		}
	}

	printf(">> class name > ");
	scanf("%s", p->name);
	printf(">> credits > ");
	scanf("%d", &(p->unit));
	printf(">> grading (1: A+~F, 2: P/F) > ");
	scanf("%d", &(p->grading));

	c[csize] = p;
	return csize + 1;
}

void editClass(struct st_class* c[], int csize){
	struct st_class* p = NULL;
	int code;

	while(1){
		printf(">> Enter a code of class > ");
		scanf("%d", &code);

		p = NULL;
		for(int i = 0; i < csize; i++){
			if(c[i]->code == code){
				p = c[i];
				break;
			}
		}

		if(p == NULL){
			printf("> No such class.\n");
		}
		else{
			break;
		}
	}
	
	printf("> Current: [%d] %s [credits %d - %s]\n", p->code, p->name, p->unit, kname[p->grading-1]);
	printf("> Enter new class name > ");
	scanf("%s", p->name);
	printf("> Enter new credits > ");
	scanf("%d", &(p->unit));
	printf("> Enter new grading(1:Grade, 2: P/F) > ");
	scanf("%d", &(p->grading));

	printf("> Modified.\n");

}


int applyMyClasses(int my[], int msize, struct st_class* c[], int csize){
	int code;
	int more = 1;
	int duplicated;
	struct st_class* p;

	while(more == 1){

		printf(">> Enter a class code > ");
		scanf("%d", &code);

		p = NULL;

		for(int i = 0; i < csize; i++){
			if(c[i]->code == code){
				p = c[i];
				break;
			}
		}

		if(p == NULL){
			printf(">> No such code of class\n");
		}
		else{
			duplicated = 0;
			for(int i = 0; i < msize; i++){
				if(my[i] == code){
					duplicated = 1;
					break;
				}
			}

			if(duplicated == 1){
				printf(">> Already applied class.\n");
			}
			else{
				my[msize] = code;
				msize++;

				printf(">> [%d] %s [credit %d - %s]\n", p->code, p->name, p->unit, kname[p->grading-1]);
			}
		}

		printf(">> Add more?(1:Yes 2:No) > ");
		scanf("%d", &more);
	}

	return msize;
}

void printMyClasses(int my[], int msize, struct st_class* c[], int csize){
	int total = 0;
	int no = 1;

	for(int i = 0;i < msize; i++){

		for(int j = 0; j < csize; j++){

			if(my[i] == c[j]->code){

				printf("%d. [%d] %s [credit %d - %s]\n", no, c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);

				total += c[j]->unit;
				no++;

				break;
			}
		}
	}

	printf("\nAll : %d credits\n", total);
}

void saveMyClass(int my[], int msize, struct st_class* c[], int csize){
	FILE* file;
	file = fopen("my_classes.txt", "w");

	int total = 0;
	int grade1 = 0;
	int grade2 = 0;

	fprintf(file,"My Classes\n");

	for(int i = 0; i < msize; i++){

		for(int j = 0; j < csize; j++){

			if(my[i] == c[j]->code){

				fprintf(file,"%d. [%d] %s [credit %d - %s]\n", i+1, c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);

				total += c[j]->unit;

				if(c[j]->grading == 1)
					grade1 += c[j]->unit;
				else
					grade2 += c[j]->unit;

				break;
			}
		}
	}

	fprintf(file, "All : %d classes, %d credits (A+~F %d credits, P/F %d credits)\n", msize, total, grade1, grade2);

	fclose(file);
}