#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h> // REQUIRED for Windows Console API color functions



#define PI 3.14159265358979323846
// Maximum size for static matrix arrays
#define MAX 10

//  GLOBAL CONSOLE VARIABLES
static HANDLE hConsole;
static WORD defaultAttributes;


// Base colors (not including intensity/bold)
#define WINDOWS_BLACK   0
#define WINDOWS_RED     FOREGROUND_RED
#define WINDOWS_GREEN   FOREGROUND_GREEN
#define WINDOWS_YELLOW  (FOREGROUND_RED | FOREGROUND_GREEN)
#define WINDOWS_BLUE    FOREGROUND_BLUE
#define WINDOWS_MAGENTA (FOREGROUND_RED | FOREGROUND_BLUE)
#define WINDOWS_CYAN    (FOREGROUND_GREEN | FOREGROUND_BLUE)
#define WINDOWS_WHITE   (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE)


//  Saves the default console attributes and initializes the handle.
void setupConsole() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    // Get the current text attributes (including background and default color)
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    defaultAttributes = consoleInfo.wAttributes;
}

/**
 * Sets the text (foreground) attributes using Windows API.
 * color_code The base color (e.g., WINDOWS_RED).
 * is_bold 1 to enable bold/high intensity, 0 otherwise.
 */
void set_color_attributes(WORD color_code, int is_bold) {
    WORD attributes = color_code;
    if (is_bold) {
        attributes |= FOREGROUND_INTENSITY;
    }
    SetConsoleTextAttribute(hConsole, attributes);
}

/**
 Resets the text attributes to the original default setting.
 */
void reset_color() {
    SetConsoleTextAttribute(hConsole, defaultAttributes);
}

// NEW USAGE MACROS (Function Calls) 
// These are used to apply the color, followed by RESET_TEXT to turn it off.

// Normal Text Colors
#define RED_TEXT        set_color_attributes(WINDOWS_RED, 0)
#define GREEN_TEXT      set_color_attributes(WINDOWS_GREEN, 0)
#define YELLOW_TEXT     set_color_attributes(WINDOWS_YELLOW, 0)
#define CYAN_TEXT       set_color_attributes(WINDOWS_CYAN, 0)

// Bold/Intense Colors
#define GREEN_BOLD      set_color_attributes(WINDOWS_GREEN, 1)
#define CYAN_BOLD       set_color_attributes(WINDOWS_CYAN, 1)

// Reset
#define RESET_TEXT      reset_color()


/**
 Clears the console screen, supporting both Windows and Unix-like systems.
 */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
  Pauses execution and waits for the user to press ENTER.
 */
void pauseScreen() {
    printf("\n");
    CYAN_TEXT;
    printf("Press ENTER to continue...");
    RESET_TEXT;

    // Clear any previous input and wait for a single ENTER
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


int askContinue(const char* operationName) {
    char choice;
    printf("\n");
    YELLOW_TEXT;
    printf("Do you want to perform another %s? (y/n) -> ", operationName);
    RESET_TEXT;

    if (scanf(" %c", &choice) == 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }

    return (choice == 'y' || choice == 'Y');
}


int showMenu() {
    clearScreen();

    CYAN_BOLD;
    printf("\n======================================\n");
    printf("      ADVANCED CALCULATOR\n");
    printf("======================================\n");
    RESET_TEXT;

    printf("  1. Basic Arithmetic\n");
    printf("  2. Trigonometric Functions\n");
    printf("  3. Matrix Operations\n");
    printf("  4. Exit\n");

    printf("\n");
    YELLOW_TEXT;
    printf("Enter choice -> ");
    RESET_TEXT;

    int choice;
    if (scanf("%d", &choice) != 1) {
        choice = 0;
    }

    while(getchar()!='\n');

    return choice;
}


void basicCalculator() {
    do {
        clearScreen();
        GREEN_BOLD;
        printf("\n-------- BASIC ARITHMETIC --------\n\n");
        RESET_TEXT;

        double a, b, r;
        char op;

        printf("Enter expression (e.g., 5 + 3): ");

        if (scanf("%lf %c %lf", &a, &op, &b) != 3) {
            RED_TEXT;
            printf("Invalid input format. Returning to menu.\n");
            RESET_TEXT;
            while(getchar()!='\n');
            pauseScreen();
            return;
        }
        while(getchar()!='\n');

        switch(op) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/':
                if (b == 0) {
                    RED_TEXT;
                    printf("Error: Division by zero.\n");
                    RESET_TEXT;
                    r = NAN;
                    break;
                }
                r = a / b; break;
            default:
                RED_TEXT;
                printf("Unknown operator.\n");
                RESET_TEXT;
                r = NAN;
                break;
        }

        if (!isnan(r)) {
            GREEN_TEXT;
            printf("\nResult = %.4f\n", r);
            RESET_TEXT;
        }

    } while (askContinue("basic calculation"));

}


void trigCalculator() {
    do {
        clearScreen();
        GREEN_BOLD;
        printf("\n------ TRIGONOMETRIC CALCULATOR ------\n\n");
        RESET_TEXT;

        char func[10];
        double input_angle, calculated_angle, result = NAN;
        char unit_choice;
        const char *unit_name = "";

        YELLOW_TEXT;
        printf("Select unit for input angle (D for Degrees / R for Radians): ");
        RESET_TEXT;
        if (scanf(" %c", &unit_choice) != 1) {
            RED_TEXT;
            printf("Invalid unit input. Returning to menu.\n");
            RESET_TEXT;
            while(getchar()!='\n');
            pauseScreen();
            return;
        }
        if (unit_choice >= 'a' && unit_choice <= 'z') {
            unit_choice = unit_choice - 32;
        }
        while(getchar()!='\n');

        if (unit_choice != 'D' && unit_choice != 'R') {
            RED_TEXT;
            printf("Invalid unit selected. Please use 'D' or 'R'. Returning to menu.\n");
            RESET_TEXT;
            pauseScreen();
            return;
        }


        printf("Enter function and angle (e.g., sin 45): ");
        if (scanf("%s %lf", func, &input_angle) != 2) {
            RED_TEXT;
            printf("Invalid input. Returning to menu.\n");
            RESET_TEXT;
            while(getchar()!='\n');
            pauseScreen();
            return;
        }
        while(getchar()!='\n');

        if (unit_choice == 'D') {
            calculated_angle = input_angle * (PI / 180.0);
            unit_name = "Degrees";
        } else {
            calculated_angle = input_angle;
            unit_name = "Radians";
        }


        if (strcmp(func,"sin") == 0) result = sin(calculated_angle);
        else if (strcmp(func,"cos") == 0) result = cos(calculated_angle);
        else if (strcmp(func,"tan") == 0) {

            int is_undefined = 0;
            if (unit_choice == 'D') {
                if (fmod(fabs(input_angle), 90.0) < 1e-9 && fmod(fabs(input_angle), 180.0) > 1e-9) {
                    is_undefined = 1;
                }
            } else {
                double odd_pi_half = calculated_angle / (PI / 2.0);
                if (fabs(fmod(odd_pi_half, 2.0) - 1.0) < 1e-9) {
                    is_undefined = 1;
                }
            }

            if (is_undefined) {
                RED_TEXT;
                printf("tan(%.4f %s) is undefined.\n", input_angle, unit_name);
                RESET_TEXT;
            } else {
                result = tan(calculated_angle);
            }
        }
        else {
            RED_TEXT;
            printf("Unknown function. Use 'sin', 'cos', or 'tan'.\n");
            RESET_TEXT;
        }

        if (!isnan(result)) {
            GREEN_TEXT;
            printf("\n%s(%.4f %s) = %.6f\n", func, input_angle, unit_name, result);
            RESET_TEXT;
        }

    } while (askContinue("trigonometric calculation"));
}


void matrixOperations() {
    do {
        clearScreen();
        GREEN_BOLD;
        printf("\n-------- MATRIX OPERATIONS --------\n\n");
        RESET_TEXT;

        int choice;
        YELLOW_TEXT;
        printf("Select Operation:\n");
        RESET_TEXT;
        printf("1. Addition\n2. Subtraction\n3. Multiplication / Dot Product\n4. Cross Product (3D vectors only)\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            RED_TEXT;
            printf("Invalid input. Returning to menu.\n");
            RESET_TEXT;
            while(getchar()!='\n');
            pauseScreen();
            return;
        }
        while(getchar()!='\n');

        int r1, c1, r2, c2;
        double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

        int proceed = 1;
        if (choice >= 1 && choice <= 4) {

            // Input Matrix A Dimensions 
            CYAN_BOLD;
            printf("\n--- Matrix A ---\n");
            RESET_TEXT;
            printf("Rows: "); scanf("%d", &r1);
            printf("Columns: "); scanf("%d", &c1);
            while(getchar()!='\n');

            // Input Matrix A Values 
            printf("Enter elements of Matrix A (%d rows, %d columns):\n", r1, c1);
            for(int i = 0; i < r1; i++){
                for(int j = 0; j < c1; j++){
                    printf("A[%d][%d]: ", i+1, j+1);
                    if(scanf("%lf", &A[i][j]) != 1) {
                        RED_TEXT;
                        printf("Invalid input! Operation cancelled.\n");
                        RESET_TEXT;
                        while(getchar()!='\n'); proceed = 0; break;
                    }
                }
                if (!proceed) break;
            }
            if (!proceed) { pauseScreen(); continue; }
            while(getchar()!='\n');


            // Input Matrix B Dimensions 
            CYAN_BOLD;
            printf("\n--- Matrix B ---\n");
            RESET_TEXT;
            printf("Rows: "); scanf("%d", &r2);
            printf("Columns: "); scanf("%d", &c2);
            while(getchar()!='\n');

            // Input Matrix B Values 
            printf("Enter elements of Matrix B (%d rows, %d columns):\n", r2, c2);
            for(int i = 0; i < r2; i++){
                for(int j = 0; j < c2; j++){
                    printf("B[%d][%d]: ", i+1, j+1);
                    if(scanf("%lf", &B[i][j]) != 1) {
                        RED_TEXT;
                        printf("Invalid input! Operation cancelled.\n");
                        RESET_TEXT;
                        while(getchar()!='\n'); proceed = 0; break;
                    }
                }
                if (!proceed) break;
            }
            if (!proceed) { pauseScreen(); continue; }
            while(getchar()!='\n');
        }

     
        switch(choice) {
            case 1: // Addition
                if(r1 != r2 || c1 != c2) {
                    RED_TEXT;
                    printf("Error: Dimensions must match for addition.\n");
                    RESET_TEXT;
                    break;
                }
                for(int i=0;i<r1;i++)
                    for(int j=0;j<c1;j++) C[i][j] = A[i][j] + B[i][j];
                GREEN_TEXT;
                printf("\nResult of Addition (%d x %d):\n", r1, c1);
                RESET_TEXT;
                for(int i=0;i<r1;i++){ for(int j=0;j<c1;j++) printf("%10.3f ", C[i][j]); printf("\n"); }
                break;

            case 2: // Subtraction
                if(r1 != r2 || c1 != c2) {
                    RED_TEXT;
                    printf("Error: Dimensions must match for subtraction.\n");
                    RESET_TEXT;
                    break;
                }
                for(int i=0;i<r1;i++)
                    for(int j=0;j<c1;j++) C[i][j] = A[i][j] - B[i][j];
                GREEN_TEXT;
                printf("\nResult of Subtraction (%d x %d):\n", r1, c1);
                RESET_TEXT;
                for(int i=0;i<r1;i++){ for(int j=0;j<c1;j++) printf("%10.3f ", C[i][j]); printf("\n"); }
                break;

            case 3: // Multiplication / Dot Product
                if(c1 != r2) {
                    RED_TEXT;
                    printf("Error: Columns of A must equal rows of B for multiplication (A x B).\n");
                    RESET_TEXT;
                    break;
                }
                for(int i=0;i<r1;i++)
                    for(int j=0;j<c2;j++){
                        C[i][j]=0;
                        for(int k=0;k<c1;k++) C[i][j]+=A[i][k]*B[k][j];
                    }
                GREEN_TEXT;
                printf("\nResult of Multiplication (%d x %d):\n", r1, c2);
                RESET_TEXT;
                for(int i=0;i<r1;i++){ for(int j=0;j<c2;j++) printf("%10.3f ", C[i][j]); printf("\n"); }
                break;

            case 4: // Cross Product (3D vectors only)
                if(!(r1==1 && r2==1 && c1==3 && c2==3)) {
                    RED_TEXT;
                    printf("Error: Cross product requires two 1x3 vectors.\n");
                    RESET_TEXT;
                    break;
                }
                // Cross product C = A x B
                C[0][0] = A[0][1]*B[0][2] - A[0][2]*B[0][1];
                C[0][1] = A[0][2]*B[0][0] - A[0][0]*B[0][2];
                C[0][2] = A[0][0]*B[0][1] - A[0][1]*B[0][0];

                GREEN_TEXT;
                printf("\nCross Product Result (1 x 3):\n");
                RESET_TEXT;
                for(int j=0;j<3;j++) printf("%10.3f ", C[0][j]);
                printf("\n");
                break;

            default:
                RED_TEXT;
                printf("Invalid choice.\n");
                RESET_TEXT;
                break;
        }

    } while (askContinue("matrix operation"));
}


int main() {
    setupConsole(); // Initialize the console for color changes
    int choice;

    do {
        choice = showMenu();

        switch (choice) {
            case 1:
                basicCalculator();
                break;
            case 2:
                trigCalculator();
                break;
            case 3:
                matrixOperations();
                break;
            case 4:
                clearScreen();
                CYAN_TEXT;
                printf("\nThank you for using the Advanced Terminal Calculator!\n\n");
                RESET_TEXT;
                break;
            default:
                clearScreen();
                RED_TEXT;
                printf("\nInvalid choice. Please select 1, 2, 3, or 4.\n");
                RESET_TEXT;
                pauseScreen();
                break;
        }
    } while (choice != 4);

    return 0;
}
