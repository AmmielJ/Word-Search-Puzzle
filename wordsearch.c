#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Declarations of the two functions you will implement
// Feel free to declare any helper functions or global variables
void printPuzzle(char** arr);
void searchPuzzle(char** arr, char* word);
int bSize;
int count = 0;
int**path = NULL;
bool foundWord = false;
int nextBaseTen;

void buildPath(){

    path = (int**)calloc(bSize, sizeof(char*));
    for(int i = 0; i < bSize; i++)
    {
        *(path+i) = (int*)calloc(bSize,sizeof(char));
    }

}

void toUpper(char* word){

    int i = 0;
    while(*(word + i) != '\0')
    {
        if(*(word + i) >= 'a' && *(word + i) <= 'z') // 'a' is 97, 'z' is 122 | 'A' is 65 'Z' is 90 || difference is 32 from x-X
        {
            *(word + i) = (*(word + i) - 32);
        }
        i++;
    }
}

void searchWord(char** arr, char* word, int r, int c, int count){

    if(foundWord) // base case: word is found, begin return from recursion calls
        return;

    if(r < 0 || c < 0 || r >= bSize || c >= bSize || *(*(arr + r) + c) != *(word + count))  //base case: out of bounds and word search not found. Return from calls
        return;

    //beging the path tracing... including path visited
    /********************************************************************************************************************** */
    int tempVal = *(*(path + r) + c);

    if(tempVal == 0)
    {
        *(*(path + r) + c) = count + 1;
    }
    else
    {
        if(count + 1 >= 10)
        {
            nextBaseTen = 100; // if the path is in the tenth place, we need move to next base 10 so least sig digit is 0 (XX0). we can add count + 1 to the LSD
        }
        else
        {
            nextBaseTen = 10; // if the path is in the once place, we need to move to the next base 10, so LSD is 0 (X0). we can add count + 1 to the LSD
        }

        *(*(path + r) + c) = (tempVal * nextBaseTen) + (count + 1); // if tempVal is 2, 2 < 10 |  (2 * 10) = 20 + count + 1 = 2X;
    }
    // end path tracing
    /********************************************************************************************************************** */

    if(*(word + (count + 1)) == '\0') //base case: check if we reached the end of the word. Word found if we did!
    {
        foundWord = true;
        return;
    }

    searchWord(arr, word, r-1, c, count+1); // look up
    searchWord(arr, word, r+1, c, count+1); // look down
    searchWord(arr, word, r, c-1, count+1); // look to the left
    searchWord(arr, word, r, c+1, count+1); // look to the right
    searchWord(arr, word, r-1, c-1, count+1); // look up/left
    searchWord(arr, word, r-1, c+1, count+1); // look up/right
    searchWord(arr, word, r+1, c-1, count+1); // look down/left
    searchWord(arr, word, r+1, c+1, count+1); // look down/right

    if (!foundWord) 
    {
        *(*(path + r) + c) = tempVal; // if we found a path, but the next letter not in vicinity, reset the path position
    }

}

// Main function, DO NOT MODIFY 	
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <puzzle file name>\n", argv[0]);
        return 2;
    }
    int i, j;
    FILE *fptr;

    // Open file for reading puzzle
    fptr = fopen(argv[1], "r");
    if (fptr == NULL) {
        printf("Cannot Open Puzzle File!\n");
        return 0;
    }

    // Read the size of the puzzle block
    fscanf(fptr, "%d\n", &bSize);
    
    // Allocate space for the puzzle block and the word to be searched
    char **block = (char**)malloc(bSize * sizeof(char*));
    char *word = (char*)malloc(20 * sizeof(char));

    // Read puzzle block into 2D arrays
    for(i = 0; i < bSize; i++) {
        *(block + i) = (char*)malloc(bSize * sizeof(char));
        for (j = 0; j < bSize - 1; ++j) {
            fscanf(fptr, "%c ", *(block + i) + j);            
        }
        fscanf(fptr, "%c \n", *(block + i) + j);
    }
    fclose(fptr);

    printf("Enter the word to search: ");
    scanf("%19s", word);
    
    // Print out original puzzle grid
    printf("\nPrinting puzzle before search:\n");
    printPuzzle(block);
    
    // Call searchPuzzle to the word in the puzzle
    searchPuzzle(block, word);
    
     // Free allocated memory
    for (i = 0; i < bSize; i++)
        free(*(block + i));
    free(block);
    free(word);

    return 0;
}

void printPuzzle(char** arr) {

    for(int i = 0; i < bSize; i++) // traverse rows
    {
        for(int j = 0; j < bSize; j++) // traverse columns
        {
            printf("%c ", *(*(arr+i) + j)); // grab the address, increment... that is move to the next address in the array... and then give me that actual data in there arr[i][j] where i is row and j is column
        }

        printf("\n");
    }
    printf("\n");

}

void printPath(int** path){

    printf("Word found!\nPrinting the search path:\n");

    for(int i = 0; i < bSize; i++)
    {
        for(int j = 0; j < bSize; j++)
        {
            printf("%-10d", *(*(path+i) + j));
        }

        printf("\n");
    }
    printf("\n");

}

void searchPuzzle(char** arr, char* word) {

    if(count == 0 && path == NULL)
    {
        toUpper(word);
        buildPath();
    }

    for(int i = 0; i < bSize; i++)
    {
        for(int j = 0; j < bSize; j++)
        {
            if(foundWord == false) // lets find the first letter and have recursion handle the rest of the word...
                searchWord(arr, word, i, j, count);
        }
    }

    if(foundWord)
        printPath(path);
    else
        printf("Word not found!\n");

}
