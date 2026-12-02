#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    //==============DAY ONE================
    printf("DUSTY SHADES - Part 1\n");
//opening the file in which the input has ben saved
   FILE *file = fopen("input.txt" , "r"); 
  char input[2025];
  int num[2025];
  int count=0;
    if(file == NULL){
    printf("Couldn't open file");
    return 1;
  }
  else {
    printf("I have successfuly opend the file\n");
  }

//breaking the different lines of the input file into separate array of each number in the line arrays  
 while(count<2025 && fgets(input,sizeof(input),file)!=NULL){
    input[strcspn(input , "\n")]='\0';
    num[count] = atoi(input);
    count++;
}
  fclose(file);

//Counting and recording repeated items
    int repeated_nums[2024];
    int repeat_counts[1024];
    int visited[2024] = {0};
    int dup_total = 0;

    for (int i = 0; i < count; i++) {
        if (visited[i] == 1) {
            continue;
        }
        int matches = 1;
        for (int j = i + 1; j < count; j++) {
            if (num[i] == num[j]) {
                matches++;
                visited[j] = 1;
            }
        }

        if (matches > 0) {
            repeated_nums[dup_total] = num[i];
            repeat_counts[dup_total] = matches;
            dup_total++;
        }
    }

//Sorting both arrays
    for (int i = 0; i < dup_total - 1; i++) {
        for (int j = i + 1; j < dup_total; j++) {
            if (repeat_counts[j] > repeat_counts[i]) {
            //swap the counts
                int temp_count = repeat_counts[i];
                repeat_counts[i] = repeat_counts[j];
                repeat_counts[j] = temp_count;

            //swap the matching numbers so they stay paired!
                int temp_num = repeated_nums[i];
                repeated_nums[i] = repeated_nums[j];
                repeated_nums[j] = temp_num;
            }
        }
    }
//printing the Top 3 and calculating their product
    double product = 1; 
    printf("Top 3 most repeated numbers:\n");
    for (int i = 0; i < 3; i++) {
        printf("#%d: Number %d (repeated %d times)\n", i + 1, repeated_nums[i], repeat_counts[i]);
        product *= repeated_nums[i];
    }
        printf("\nProduct of the top 3 numbers: %.0lf\n", product);
printf("THIS IS THE START OF DAY ONE ,PART TWO\n");
printf("This part is for getting the least frequent numbers in the list\n");

//Sorting both arrays in the reverse order
    for (int i = 0; i < dup_total - 1; i++) {
        for (int j = i + 1; j < dup_total; j++) {
            if (repeat_counts[j] < repeat_counts[i]) {
            //swap the counts
                int temp_count = repeat_counts[i];
                repeat_counts[i] = repeat_counts[j];
                repeat_counts[j] = temp_count;

            //swap the matching numbers so they stay paired!
                int temp_num = repeated_nums[i];
                repeated_nums[i] = repeated_nums[j];
                repeated_nums[j] = temp_num;
            }
        }
    }
//printing the least 3 and calculating their product
    double product_least = 1; 
    printf("Top 3 least repeated numbers:\n");
    for (int i = 0; i < 3 && dup_total; i++) {
        printf("#%d: Number %d (repeated %d times)\n", i + 1, repeated_nums[i], repeat_counts[i]);
        product_least *= repeated_nums[i];
    }
        printf("\nProduct of the leat 3 frequent numbers: %.0lf\n", product_least);
return 0;    
}