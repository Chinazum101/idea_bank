#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>

struct idea {
    int idea_id;
    char idea_content[1050];
    char idea_category[100];
};

void add_idea(FILE *fptr, int idea_id);
void view_ideas(FILE *fptr);
void view_categories(FILE *fptr);
void delete_all(FILE *fptr);
int main(){

    FILE *fptr;
    int choice;
    int idea_id = 1;

    fptr = fopen("ideas.txt", "a");
    if (fptr == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fflush(fptr);
    fclose(fptr);

    while(1) {
        printf("\nWelcome to my Idea Bank.\n");
        printf("******************************************************************\n");
        printf("Please notice that you can only enter three ideas at a time.\n");
        printf("Think well, use your idea tokens wisely. Get ready to bank your ideas.\n");
        printf("******************************************************************\n");
        printf("1. Add Idea\n");
        printf("2. View all Ideas\n");
        printf("3. View Idea categories.\n");
        printf("4. Delete all ideas.\n");
        printf("5. Exit.\n");
        printf("Kindly select your desired option: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1:
                fptr = fopen("ideas.txt", "a");
                add_idea(fptr, idea_id);
                fclose(fptr);
                idea_id++;
                break;

            case 2:
                fptr = fopen("ideas.txt", "r");
                view_ideas(fptr);
                fclose(fptr);
                break;

            case 3:
                fptr = fopen("ideas.txt", "r");
                view_categories(fptr);
                fclose(fptr);
                break;

            case 4:
                fptr=fopen("ideas.txt","w");
                delete_all(fptr);
                fclose(fptr);
                break;

            case 5:
                printf("I hope you enjoyed relieving yourself of your intuitive ideas sire. Bye for now.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}

void add_idea(FILE *fptr, int idea_id) {
    struct idea new_idea;
    new_idea.idea_id = idea_id;

    printf("Idea %d\n", idea_id);
    printf("Enter your Idea: ");
    fgets(new_idea.idea_content, sizeof(new_idea.idea_content), stdin);
    new_idea.idea_content[strcspn(new_idea.idea_content, "\n")] = 0;

    printf("What is the category of this your intuitive idea sire? ");
    fgets(new_idea.idea_category, sizeof(new_idea.idea_category), stdin);
    new_idea.idea_category[strcspn(new_idea.idea_category, "\n")] = 0;

    printf("Your idea has been successfully stored sire.\n");

    fprintf(fptr, "%d-%s|%s\n",
            new_idea.idea_id,
            new_idea.idea_content,
            new_idea.idea_category);

    printf("==============================================================================\n");
}

void view_ideas(FILE *fptr) {
    char line[1200];
    int id;
    char content[1050];
    char category[100];

     while(fgets(line,sizeof(line),fptr)){
        sscanf(line, "%d-%[^|]%s",&id, content,category);
     printf("Idea %d: \n",id);
     printf("Idea Content: %s\n",content);
     printf("Category: %s\n",category);
     }
fclose(fptr);
}
void view_categories(FILE *fptr) {
    char line[1200];
    int id;
    char content[1050];
    char category[100];

 while(fgets(line,sizeof(line),fptr)){
    sscanf(line, "%d-%[^|]%s",&id, content,category);
     printf("%d: \n",id);
     printf("%s\n",category);

     }
     fclose(fptr);
}
void delete_all(FILE *fptr){
    fflush(fptr);
    printf("All previous ideas have been successfully deleted.\n");
    fclose(fptr);
}
