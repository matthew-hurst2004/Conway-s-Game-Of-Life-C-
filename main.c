#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define ALIVE          "\xE2\x96\x88"
#define DEAD           " "

#define NUM_ROWS       32
#define NUM_COLS       128
#define FRAME_DELAY_MS 500

int original_map[NUM_ROWS][NUM_COLS];
int new_map[NUM_ROWS][NUM_COLS];

/**
* @brief Initializes map with random alive cells
*/
void init_map(void)
{
    srand((unsigned)time(NULL));
    for (int r = 0; r < NUM_ROWS; r++)
    {
        for (int c = 0; c < NUM_COLS; c++)
        {
            original_map[r][c] = rand() % 2;  // 0 or 1 randomly
        }
    }
}

/**
* @brief Sets the original map to the new map
*
* In other words, pushes to a new generation
*/
void reset_map(void)
{
    for (int i = 0; i < NUM_ROWS; i++)
    {
        for (int j = 0; j < NUM_COLS; j++)
        {
            original_map[i][j] = new_map[i][j];
        }
    }
}

/**
* @brief Updates the display based on the status of a cell
*
* @param map Pointer to a 2D array of the generation map
*/
void update_display(int map[NUM_ROWS][NUM_COLS])
{
    printf("\033[H"); // Reset cursor to the top-left

    for (int i = 0; i < NUM_ROWS; i++)
    {
        for (int j = 0; j < NUM_COLS; j++)
        {
            if (map[i][j])
            {
                printf(ALIVE);
            }
            else
            {
                printf(DEAD);
            }
        }
        printf("\n");
    }
    fflush(stdout); // Flush stdout to ensure immediate printing
}

/**
* @brief Counts the neighbors of a given cell
* 
* @param map Pointer to a 2D map to check against
* @param row Row of the checked cell
* @param col Column of the checked cell
* 
* @return Returns an integer indicating how many neighbors a cell has
*/
int count_neighbors(int map[NUM_ROWS][NUM_COLS], int row, int col)
{
    int neighbors = 0;
    for (int r = -1; r <= 1; r++) {
        for (int c = -1; c <= 1; c++) {
            if (r == 0 && c == 0) continue; // skip self
            int nr = row + r;
            int nc = col + c;
            if (nr >= 0 && nr < NUM_ROWS && nc >= 0 && nc < NUM_COLS)
                neighbors += map[nr][nc];
        }
    }
    return neighbors;
}

/**
* @brief Logic for determining the fate of a cell in the next generation
*
* @param map Pointer to the 2D generation map
* @param newmap Pointer to the new 2D generation map to write to
* @param row Row of the cell to handle
* @param col Column of the cell to handle
*/
void handle_cell(int map[NUM_ROWS][NUM_COLS], int newmap[NUM_ROWS][NUM_COLS], 
                 int row, int col)
{
    int neighbors = count_neighbors(map, row, col);
    
    // Underpopulation
    if (neighbors < 2)
    {
        newmap[row][col] = 0;
        return;
    }

    // Overpopulation
    if (neighbors > 3)
    {
        newmap[row][col] = 0;
        return;
    }

    // Persist to next generation
    if (((neighbors == 2) || (neighbors == 3)) && map[row][col])
    {
        // do nothing
        return;
    }

    // Dead cell come to life
    if ((neighbors == 3) && (map[row][col] == 0))
    {
        newmap[row][col] = 1;
        return;
    }
}

/**
* @brief Main logic loop and setup
*/
int main(void)
{
    SetConsoleOutputCP(CP_UTF8); // Windows command to set UTF-8 encoding
                                 // Necessary to see the full-block char

    init_map();                  // Randomly initialize map

    printf("\033[2J");           // Clear screen (for good measure)

    while (1)                    // Start game loop
    {
        for (int i = 0; i < NUM_ROWS; i++)
        {
            for (int j = 0; j < NUM_COLS; j++)
            {
                handle_cell(original_map, new_map, i, j);
            }
        }

        update_display(new_map); // Update the display w/ new map
        reset_map();             
        Sleep(FRAME_DELAY_MS);              // Have slight delay so game is visible
    }
    return 0;
}